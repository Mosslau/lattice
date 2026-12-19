// project/runtime.h —— 车载信号运行时 · 组合根 / 依赖注入 / 解码器注册表
// 验证环境：Apple clang，C++17
#pragma once

#include <memory>
#include <string>
#include <vector>

#include "pipeline.h"
#include "signal.h"

namespace edgedemo {

class DecoderRegistry {
public:
    void add(std::unique_ptr<ISignalDecoder> decoder);
    const ISignalDecoder* find(const Frame& frame) const;
    std::size_t size() const { return decoders_.size(); }

private:
    std::vector<std::unique_ptr<ISignalDecoder>> decoders_;
};

// 组合根：注入解码器表与管线（不 new 具体阶段；测试可替换 mock）
class SignalRuntime {
public:
    SignalRuntime(DecoderRegistry registry, Pipeline pipeline)
        : registry_(std::move(registry)), pipeline_(std::move(pipeline)) {}

    bool handle(const Frame& frame, Signal& out, std::string& err);
    const Pipeline& pipeline() const { return pipeline_; }

private:
    DecoderRegistry registry_;
    Pipeline pipeline_;
};

}  // namespace edgedemo
