// examples/ex04-canlog-handle.cpp —— RAII 文件句柄（车载 CAN 日志记录）
// 验证环境：Apple clang（g++ 兼容），C++17
// 编译：g++ -Wall -Wextra -std=c++17 ex04-canlog-handle.cpp -o ex04
// 运行：./ex04
// 已验证：本环境编译零警告，写入 /tmp/ph03_canlog_test.log 并回读打印
#include <cstdio>
#include <iostream>
#include <string>
#include <utility>

class CanLogWriter {
public:
    explicit CanLogWriter(const std::string& path) {
        file_ = std::fopen(path.c_str(), "ab");
        // 为聚焦 RAII，打开失败用 operator bool 检查而非抛异常——异常属于 ph07 阶段
        if (!file_) std::fprintf(stderr, "error: cannot open %s\n", path.c_str());
    }
    ~CanLogWriter() {
        if (file_) { std::fflush(file_); std::fclose(file_); }   // 析构自动关闭
    }
    // 文件句柄独占：禁止拷贝，允许移动（Rule of 5）
    CanLogWriter(const CanLogWriter&) = delete;
    CanLogWriter& operator=(const CanLogWriter&) = delete;
    CanLogWriter(CanLogWriter&& o) noexcept : file_(o.file_) { o.file_ = nullptr; }
    CanLogWriter& operator=(CanLogWriter&& o) noexcept {
        if (this != &o) {
            if (file_) { std::fflush(file_); std::fclose(file_); }
            file_ = o.file_;
            o.file_ = nullptr;
        }
        return *this;
    }

    bool append(unsigned id, const std::string& bytes) {
        if (!file_) return false;
        return std::fprintf(file_, "id=0x%03X data=%s\n", id, bytes.c_str()) >= 0;
    }
    bool flush() { return file_ && std::fflush(file_) == 0; }
    explicit operator bool() const { return file_ != nullptr; }

private:
    std::FILE* file_ = nullptr;
};

int main() {
    const char* path = "/tmp/ph03_canlog_test.log";
    {
        CanLogWriter log(path);
        if (!log) { std::cerr << "failed to open CAN log\n"; return 1; }
        log.append(0x0B4, "00 1C 84 00 E2 04 00 00");
        log.append(0x0AA, "00 19 50 19 64 18 EC 19");
        log.flush();
        std::cout << "CAN frames written\n";
    }  // log 析构自动 fclose

    std::cout << "--- CAN log file content ---\n";
    std::FILE* f = std::fopen(path, "r");
    if (f) {
        char buf[256];
        while (std::fgets(buf, sizeof(buf), f)) std::cout << buf;
        std::fclose(f);
    }
    return 0;
}
