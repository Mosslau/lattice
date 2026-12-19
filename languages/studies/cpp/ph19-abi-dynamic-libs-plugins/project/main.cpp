// project/main.cpp —— 信号解码插件宿主（dlopen 加载后端，ph19 project）
// 核心链路：dlopen → dlsym("decoder_get_api") → 校验 api_major → create/destroy RAII
//          → decode/describe 能力调用 → 按错误码分支，不按插件名特判。
#include <dlfcn.h>

#include <cstdio>
#include <cstdlib>
#include <stdexcept>
#include <string>

#include "decoder_api.h"

namespace {

class DlHandle {
public:
    explicit DlHandle(const std::string& path) : handle_(dlopen(path.c_str(), RTLD_NOW)) {
        if (handle_ == nullptr)
            throw std::runtime_error("dlopen '" + path + "' 失败: " + dlerror());
    }
    ~DlHandle() { dlclose(handle_); }
    DlHandle(const DlHandle&) = delete;
    DlHandle& operator=(const DlHandle&) = delete;
    void* get() const { return handle_; }

private:
    void* handle_;
};

class DecoderSession {
public:
    DecoderSession(const std::string& path, const char* config, int need_major) : lib_(path) {
        void* sym = dlsym(lib_.get(), "decoder_get_api");
        if (sym == nullptr) throw std::runtime_error("dlsym decoder_get_api 失败");
        api_ = reinterpret_cast<const decoder_api* (*)()>(sym)();
        if (api_ == nullptr || api_->api_major != need_major)
            throw std::runtime_error("插件 ABO 版本不兼容");
        if (api_->create == nullptr || api_->destroy == nullptr || api_->decode == nullptr)
            throw std::runtime_error("插件功能表不完整");
        dec_ = api_->create(config);
        if (dec_ == nullptr) throw std::runtime_error("插件 create 失败");
    }
    ~DecoderSession() {
        if (api_ != nullptr && dec_ != nullptr) api_->destroy(dec_);
    }
    DecoderSession(const DecoderSession&) = delete;
    DecoderSession& operator=(const DecoderSession&) = delete;

    const decoder_api* api() const { return api_; }
    const decoder* dec() const { return dec_; }

private:
    DlHandle lib_;
    const decoder_api* api_ = nullptr;
    decoder* dec_ = nullptr;
};

int run_case(const DecoderSession& s, const char* payload, double expect, int expect_rc) {
    double out = -1.0;
    const int rc = s.api()->decode(s.dec(), payload, &out);
    if (rc != expect_rc) {
        std::printf("  [FAIL] payload=%s rc=%d expect=%d\n", payload, rc, expect_rc);
        return 1;
    }
    if (rc == DECODER_OK && (out < expect - 1e-9 || out > expect + 1e-9)) {
        std::printf("  [FAIL] payload=%s out=%.4f expect=%.4f\n", payload, out, expect);
        return 1;
    }
    std::printf("  [OK] payload=%-8s rc=%d out=%.2f\n", payload, rc, out);
    return 0;
}

int run(const std::string& path) {
    int fails = 0;
    DecoderSession s(path, nullptr, 1);
    std::printf("plugin=%s desc=%s\n", path.c_str(), s.api()->describe(s.dec()));

    if (path.find("raw_decoder") != std::string::npos) {
        fails += run_case(s, "36.5", 36.5, DECODER_OK);
        fails += run_case(s, "300", 0.0, DECODER_ERR_RANGE);
        fails += run_case(s, "0C1C", 0.0, DECODER_ERR_UNSUPPORTED);
        fails += run_case(s, "abc", 0.0, DECODER_ERR_UNSUPPORTED);
    } else {
        fails += run_case(s, "0C1C", 31.0, DECODER_OK);
        fails += run_case(s, "0020", 0.32, DECODER_OK);
        fails += run_case(s, "36.5", 0.0, DECODER_ERR_UNSUPPORTED);
        fails += run_case(s, "FFFF", 0.0, DECODER_ERR_RANGE);
    }
    if (fails != 0) throw std::runtime_error("插件能力测试失败");
    std::printf("decoder plugin host: OK\n");
    return 0;
}

}  // namespace

int main(int argc, char** argv) {
    if (argc < 2) {
        std::fprintf(stderr, "usage: %s <plugin.dylib>\n", argv[0]);
        return 2;
    }
    try {
        return run(argv[1]);
    } catch (const std::exception& e) {
        std::fprintf(stderr, "fatal: %s\n", e.what());
        return 1;
    }
}
