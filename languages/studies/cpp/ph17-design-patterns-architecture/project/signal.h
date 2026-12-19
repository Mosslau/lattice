// project/signal.h —— 车载信号解码管线 demo · 信号模型与解码策略抽象
// 验证环境：Apple clang，C++17；make / make run / make test（产物在 /tmp）
#pragma once

#include <array>
#include <cstdint>
#include <memory>
#include <optional>
#include <string>

namespace edgedemo {

// 一帧 CAN 数据（只读视图语义，不拥有缓冲）
struct Frame {
    std::uint8_t bus = 0;
    std::uint32_t id = 0;
    std::array<std::uint8_t, 8> data{};
};

struct Signal {
    std::string name;
    double value = 0.0;
};

// 策略接口：不同帧布局/位序的车型适配通过注入不同解码器完成
class ISignalDecoder {
public:
    virtual ~ISignalDecoder() = default;
    virtual std::string name() const = 0;
    virtual bool matches(const Frame& frame) const = 0;
    virtual std::optional<Signal> decode(const Frame& frame) const = 0;
};

// Toyota 风格的车速解码：bus0 / 0x0B4，大端 16 位，factor 0.01
class SpeedDecoder final : public ISignalDecoder {
public:
    std::string name() const override { return "speed_decoder"; }
    bool matches(const Frame& frame) const override;
    std::optional<Signal> decode(const Frame& frame) const override;
};

// 点火开关解码：bus0 / 0x1A0，大端 1 位
class IgnitionDecoder final : public ISignalDecoder {
public:
    std::string name() const override { return "ignition_decoder"; }
    bool matches(const Frame& frame) const override;
    std::optional<Signal> decode(const Frame& frame) const override;
};

}  // namespace edgedemo
