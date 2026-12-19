// project/pipeline.cpp —— 车载信号处理管线（ph17 demo）
#include "pipeline.h"

namespace edgedemo {

void AlertCounter::on_alert(const std::string& message, double value) {
    ++count_;
    last_ = message + " (" + std::to_string(value) + ")";
}

bool RangeFilterStage::process(Signal& signal, std::string& err) {
    if (signal.name != name_) return true;  // 无关信号放行给后续阶段
    if (signal.value < lo_ || signal.value > hi_) {
        err = "signal out of range: " + signal.name;
        return false;
    }
    return true;
}

bool ThresholdAlertStage::process(Signal& signal, std::string& err) {
    (void)err;
    if (signal.name == name_ && signal.value > threshold_) {
        observer_.on_alert(label_, signal.value);
    }
    return true;
}

void Pipeline::add_stage(std::unique_ptr<IPipelineStage> stage) {
    stages_.push_back(std::move(stage));
}

bool Pipeline::run(Signal& signal, std::string& err) {
    for (auto& stage : stages_) {
        if (!stage->process(signal, err)) return false;
    }
    return true;
}

std::vector<std::string> Pipeline::describe() const {
    std::vector<std::string> names;
    for (const auto& s : stages_) names.push_back(s->name());
    return names;
}

}  // namespace edgedemo
