// exercises/sol-04-pipeline-stage.cpp —— 练习 4 参考实现：为处理管线抽象 IPipelineStage 接口
// clang++ -std=c++17 -Wall -Wextra sol-04-pipeline-stage.cpp -o /tmp/ph17-sol04 && /tmp/ph17-sol04
#include <cassert>
#include <cstdio>
#include <memory>
#include <string>
#include <vector>

struct Signal { std::string name; double value; };

class IPipelineStage {
public:
    virtual ~IPipelineStage() = default;
    virtual bool process(Signal& s, std::string& err) = 0;
    virtual std::string describe() const = 0;
};

class RangeStage final : public IPipelineStage {
public:
    RangeStage(std::string n, double lo, double hi) : n_(std::move(n)), lo_(lo), hi_(hi) {}
    bool process(Signal& s, std::string& err) override {
        if (s.name == n_ && (s.value < lo_ || s.value > hi_)) {
            err = "out of range";
            return false;
        }
        return true;
    }
    std::string describe() const override { return "range(" + n_ + ")"; }
private:
    std::string n_;
    double lo_, hi_;
};

class ScaleStage final : public IPipelineStage {
public:
    ScaleStage(std::string n, double k) : n_(std::move(n)), k_(k) {}
    bool process(Signal& s, std::string& err) override {
        (void)err;
        if (s.name == n_) s.value *= k_;
        return true;
    }
    std::string describe() const override { return "scale(" + n_ + ")"; }
private:
    std::string n_;
    double k_;
};

class Pipeline {
public:
    void add(std::unique_ptr<IPipelineStage> st) { stages_.push_back(std::move(st)); }
    bool run(Signal& s, std::string& err) {
        for (auto& st : stages_) if (!st->process(s, err)) return false;
        return true;
    }
    std::string describe() const {
        std::string out;
        for (auto& st : stages_) { if (!out.empty()) out += " -> "; out += st->describe(); }
        return out;
    }
private:
    std::vector<std::unique_ptr<IPipelineStage>> stages_;
};

int main() {
    Pipeline p;
    p.add(std::make_unique<RangeStage>("speed", 0.0, 120.0));
    p.add(std::make_unique<ScaleStage>("speed", 0.277778)); // km/h -> m/s
    Signal s{"speed", 36.0};
    std::string err;
    assert(p.run(s, err));
    assert(s.value > 9.99 && s.value < 10.01);
    assert(p.describe() == "range(speed) -> scale(speed)");
    Signal bad{"speed", 150.0};
    assert(!p.run(bad, err) && err == "out of range");
    std::printf("sol-04 OK (converted=%.3f)\n", s.value);
    return 0;
}
