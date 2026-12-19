// project/pipeline.h —— 车载信号处理管线 · 阶段抽象 + 观察者
// 验证环境：Apple clang，C++17
#pragma once

#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "signal.h"

namespace edgedemo {

// 观察者接口：告警消费者（日志/上报/测试监视器）实现它
class IAlertObserver {
public:
    virtual ~IAlertObserver() = default;
    virtual void on_alert(const std::string& message, double value) = 0;
};

// 一个简单的观察者实现：统计告警次数并打印（可换为遥测上报）
class AlertCounter final : public IAlertObserver {
public:
    void on_alert(const std::string& message, double value) override;
    int count() const { return count_; }
    const std::string& last() const { return last_; }

private:
    int count_ = 0;
    std::string last_;
};

// 阶段接口：管线按顺序处理每个信号（策略/IPipelineStage 接口隔离）
class IPipelineStage {
public:
    virtual ~IPipelineStage() = default;
    virtual std::string name() const = 0;
    virtual bool process(Signal& signal, std::string& err) = 0;
};

// 过滤阶段：只放行指定名称且值在 [lo, hi] 内的信号
class RangeFilterStage final : public IPipelineStage {
public:
    RangeFilterStage(std::string signal_name, double lo, double hi)
        : name_(std::move(signal_name)), lo_(lo), hi_(hi) {}
    std::string name() const override { return "range_filter(" + name_ + ")"; }
    bool process(Signal& signal, std::string& err) override;

private:
    std::string name_;
    double lo_;
    double hi_;
};

// 告警阶段：超过阈值时通知被注入的观察者（观察者模式）
class ThresholdAlertStage final : public IPipelineStage {
public:
    ThresholdAlertStage(std::string signal_name, double threshold, IAlertObserver& observer,
                        std::string label)
        : name_(std::move(signal_name)), threshold_(threshold), observer_(observer),
          label_(std::move(label)) {}
    std::string name() const override { return "alert(" + name_ + ")"; }
    bool process(Signal& signal, std::string& err) override;

private:
    std::string name_;
    double threshold_;
    IAlertObserver& observer_;
    std::string label_;
};

// 管线：组合多个阶段（组合优先于继承；阶段由组合根注入）
class Pipeline {
public:
    void add_stage(std::unique_ptr<IPipelineStage> stage);
    bool run(Signal& signal, std::string& err);
    std::vector<std::string> describe() const;

private:
    std::vector<std::unique_ptr<IPipelineStage>> stages_;
};

}  // namespace edgedemo
