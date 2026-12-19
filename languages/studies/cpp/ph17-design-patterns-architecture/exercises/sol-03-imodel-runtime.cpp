// exercises/sol-03-imodel-runtime.cpp —— 练习 3 参考实现：为端侧推理抽象 IModelRuntime 接口
// clang++ -std=c++17 -Wall -Wextra sol-03-imodel-runtime.cpp -o /tmp/ph17-sol03 && /tmp/ph17-sol03
#include <cassert>
#include <cstdio>
#include <memory>
#include <string>
#include <vector>

// 推理后端契约：模型加载/推理/描述（opaque 资源由实现类管理）
class IModelRuntime {
public:
    virtual ~IModelRuntime() = default;
    virtual std::string name() const = 0;
    virtual double predict(const std::vector<double>& x) const = 0;
};

class LinearRuntime final : public IModelRuntime {
public:
    LinearRuntime(std::string name, double w, double b) : name_(std::move(name)), w_(w), b_(b) {}
    std::string name() const override { return name_; }
    double predict(const std::vector<double>& x) const override {
        double s = b_;
        for (double v : x) s += v * w_;
        return s;
    }
private:
    std::string name_;
    double w_, b_;
};

class Layer final {
public:
    explicit Layer(const IModelRuntime& rt) : rt_(rt) {}
    double run(const std::vector<double>& x) const { return rt_.predict(x); }
    std::string name() const { return rt_.name(); }
private:
    const IModelRuntime& rt_;
};

int main() {
    LinearRuntime fast("int8-linear", 0.5, 1.0);
    Layer layer(fast);
    const std::vector<double> x{2.0, 4.0};
    assert(layer.run(x) == 4.0);
    assert(layer.name() == "int8-linear");
    std::printf("sol-03 OK (pred=%.2f)\n", layer.run(x));
    return 0;
}
