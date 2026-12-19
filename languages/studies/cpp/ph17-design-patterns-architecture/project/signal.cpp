// project/signal.cpp —— 车载信号解码策略实现（ph17 demo）
#include "signal.h"

#include <cmath>

namespace edgedemo {

namespace {
// Motorola 大端：start 为 MSB 位号，字节内 7→0 后跳下一字节 7
std::uint64_t get_be(const std::array<std::uint8_t, 8>& f, std::uint32_t start,
                     std::uint32_t len) {
    std::uint64_t raw = 0;
    std::uint32_t p = start;
    for (std::uint32_t i = 0; i < len; ++i) {
        raw = (raw << 1) | ((f[p / 8] >> (p % 8)) & 1u);
        p = (p % 8 == 0u) ? p + 15u : p - 1u;
    }
    return raw;
}
}  // namespace

bool SpeedDecoder::matches(const Frame& f) const { return f.bus == 0 && f.id == 0x0B4; }

std::optional<Signal> SpeedDecoder::decode(const Frame& f) const {
    if (!matches(f)) return std::nullopt;
    const double v = static_cast<double>(get_be(f.data, 7, 16)) * 0.01;
    if (v < 0.0 || v > 250.0) return std::nullopt;
    return Signal{"speed_kmh", v};
}

bool IgnitionDecoder::matches(const Frame& f) const { return f.bus == 0 && f.id == 0x1A0; }

std::optional<Signal> IgnitionDecoder::decode(const Frame& f) const {
    if (!matches(f)) return std::nullopt;
    return Signal{"ignition", static_cast<double>(get_be(f.data, 7, 1))};
}

}  // namespace edgedemo
