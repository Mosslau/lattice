// project/runtime.cpp —— 车载信号运行时实现（ph17 demo）
#include "runtime.h"

namespace edgedemo {

void DecoderRegistry::add(std::unique_ptr<ISignalDecoder> decoder) {
    decoders_.push_back(std::move(decoder));
}

const ISignalDecoder* DecoderRegistry::find(const Frame& frame) const {
    for (const auto& d : decoders_) {
        if (d->matches(frame)) return d.get();
    }
    return nullptr;
}

bool SignalRuntime::handle(const Frame& frame, Signal& out, std::string& err) {
    const ISignalDecoder* decoder = registry_.find(frame);
    if (!decoder) {
        err = "no decoder for frame";
        return false;
    }
    auto decoded = decoder->decode(frame);
    if (!decoded) {
        err = "decode failed: " + decoder->name();
        return false;
    }
    out = *decoded;
    return pipeline_.run(out, err);
}

}  // namespace edgedemo
