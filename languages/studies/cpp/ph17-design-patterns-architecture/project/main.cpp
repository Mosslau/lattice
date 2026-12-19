// project/main.cpp —— 车载信号解码管线 demo · 自测与演示（ph17 project）
#include <array>
#include <cassert>
#include <cstdio>
#include <string>

#include "pipeline.h"
#include "runtime.h"
#include "signal.h"

namespace {
using namespace edgedemo;

Frame make_speed(double kmh) {
    Frame f;
    f.bus = 0;
    f.id = 0x0B4;
    auto raw = static_cast<std::uint64_t>(static_cast<long long>(kmh / 0.01 + 0.5));
    std::uint32_t p = 7;
    for (int i = 0; i < 16; ++i) {
        const auto mask = static_cast<std::uint8_t>(1u << (p % 8));
        const auto bit = (raw >> (15 - i)) & 1u;
        if (bit) f.data[p / 8] |= mask;
        p = (p % 8 == 0) ? p + 15 : p - 1;
    }
    return f;
}

Frame make_ign(bool on) {
    Frame f;
    f.bus = 0;
    f.id = 0x1A0;
    if (on) f.data[0] = 0x80;
    return f;
}
}  // namespace

int main() {
    AlertCounter alerts;
    DecoderRegistry decoders;
    decoders.add(std::make_unique<SpeedDecoder>());
    decoders.add(std::make_unique<IgnitionDecoder>());

    Pipeline pipeline;
    pipeline.add_stage(std::make_unique<RangeFilterStage>("speed_kmh", 0.0, 120.0));
    pipeline.add_stage(std::make_unique<ThresholdAlertStage>("speed_kmh", 80.0, alerts, "overspeed"));

    SignalRuntime runtime(std::move(decoders), std::move(pipeline));

    Signal out;
    std::string err;
    assert(runtime.handle(make_speed(36.5), out, err));
    assert(out.name == "speed_kmh" && out.value > 36.4 && out.value < 36.6);
    assert(alerts.count() == 0);

    assert(runtime.handle(make_speed(95.0), out, err));
    assert(alerts.count() == 1);
    assert(alerts.last().find("overspeed") != std::string::npos);

    assert(runtime.handle(make_ign(true), out, err));
    assert(out.name == "ignition" && out.value == 1.0);

    const Frame unknown{0, 0x7FF, {0}};
    assert(!runtime.handle(unknown, out, err));
    assert(err == "no decoder for frame");

    assert(runtime.pipeline().describe().size() == 2);
    std::printf("ph17 edgedemo OK (alerts=%d last=%s)\n", alerts.count(), alerts.last().c_str());
    return 0;
}
