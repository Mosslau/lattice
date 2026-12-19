// sol-03-signal-tree.cpp —— 练习 3 参考实现：信号处理树 demo
// 对应主文档 3.3/3.11 与 roadmap §21 练习「信号处理树 demo」。
// 教学点：处理树是一棵「算子树」，本练习用树结构 + 递归做三件事：
// ① 后序遍历自底向上求值（scale=输入×系数，merge=子节点求和，source=源值）；
// ② 先序遍历打印处理树；③ 递归统计节点数/叶子数/最大深度。子节点用 unique_ptr 持有（RAII）。
// 边界：scale 子树个数不合法时求值抛 std::logic_error（显式校验）。
// 复杂度：单次 eval/统计 O(节点数)；递归深度受树的形状约束。
// 验证环境：Apple clang（/usr/bin/clang++），macOS arm64 + libc++
// 编译/运行：clang++ -std=c++20 -Wall -Wextra sol-03-signal-tree.cpp -o /tmp/ph21-sol03 && /tmp/ph21-sol03
// 验证状态：已验证（编译零警告、断言全绿、退出码 0）
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

void require(bool cond, const char* what) {
    if (!cond) {
        std::cerr << "FAIL: " << what << '\n';
        std::exit(1);
    }
}

enum class op_kind { source, scale, merge };

const char* kind_name(op_kind k) {
    switch (k) {
        case op_kind::source: return "source";
        case op_kind::scale: return "scale";
        case op_kind::merge: return "merge";
    }
    return "?";
}

class stage_node {
public:
    stage_node(op_kind kind, std::string name, double value)
        : kind_{kind}, name_{std::move(name)}, value_{value} {}

    void add_child(std::unique_ptr<stage_node> child) { children_.push_back(std::move(child)); }

    // 后序遍历：先算孩子再算自己 —— 信号值自底向上流动
    double eval() const {
        if (kind_ == op_kind::source) return value_;
        if (kind_ == op_kind::scale) {
            if (children_.size() != 1) throw std::logic_error("scale must have exactly 1 child");
            return children_[0]->eval() * value_;      // value_ 是缩放系数
        }
        if (children_.size() < 2) throw std::logic_error("merge must have at least 2 children");
        double sum = 0.0;
        for (const auto& child : children_) sum += child->eval();
        return sum;
    }

    std::size_t node_count() const {
        std::size_t total = 1;
        for (const auto& child : children_) total += child->node_count();
        return total;
    }
    std::size_t leaf_count() const {
        if (children_.empty()) return 1;
        std::size_t total = 0;
        for (const auto& child : children_) total += child->leaf_count();
        return total;
    }
    std::size_t max_depth() const {
        std::size_t best = 0;
        for (const auto& child : children_) best = std::max(best, child->max_depth());
        return best + 1;
    }
    void print(int depth = 0) const {                  // 先序遍历：打印缩进处理树
        for (int i = 0; i < depth; ++i) std::cout << "  ";
        std::cout << kind_name(kind_) << ' ' << name_ << " (value=" << eval() << ")\n";
        for (const auto& child : children_) child->print(depth + 1);
    }

private:
    op_kind kind_;
    std::string name_;
    double value_;
    std::vector<std::unique_ptr<stage_node>> children_;
};

std::unique_ptr<stage_node> make_source(const std::string& name, double value) {
    return std::make_unique<stage_node>(op_kind::source, name, value);
}
std::unique_ptr<stage_node> make_scale(const std::string& name, double factor,
                                       std::unique_ptr<stage_node> child) {
    auto node = std::make_unique<stage_node>(op_kind::scale, name, factor);
    node->add_child(std::move(child));
    return node;
}
std::unique_ptr<stage_node> make_merge(const std::string& name,
                                       std::unique_ptr<stage_node> a,
                                       std::unique_ptr<stage_node> b) {
    auto node = std::make_unique<stage_node>(op_kind::merge, name, 0.0);
    node->add_child(std::move(a));
    node->add_child(std::move(b));
    return node;
}

void demo_tree() {
    // merge(scale(source speed 36 km/h, 0.277778), source temp 20)
    auto tree = make_merge("combine",
                           make_scale("kmh_to_ms", 0.277778, make_source("speed_kmh", 36.0)),
                           make_source("temp_c", 20.0));
    std::cout << "--- signal tree ---\n";
    tree->print();
    require(tree->eval() > 29.99 && tree->eval() < 30.01, "merge eval = 10 + 20");
    require(tree->node_count() == 4, "4 nodes in this tree");
    require(tree->leaf_count() == 2, "2 leaves");
    require(tree->max_depth() == 3, "deepest path merge->scale->source is depth 3");
}

void demo_boundaries() {
    auto bad_scale = std::make_unique<stage_node>(op_kind::scale, "lonely_scale", 2.0);
    bool threw = false;
    try { (void)bad_scale->eval(); } catch (const std::logic_error&) { threw = true; }
    require(threw, "scale with 0 children throws logic_error");

    auto bad_merge = std::make_unique<stage_node>(op_kind::merge, "lonely_merge", 0.0);
    threw = false;
    try { (void)bad_merge->eval(); } catch (const std::logic_error&) { threw = true; }
    require(threw, "merge with <2 children throws logic_error");
    std::cout << "  boundary: invalid subtree shapes rejected\n";
}

}  // namespace

int main() {
    demo_tree();
    demo_boundaries();
    std::cout << "sol-03-signal-tree OK\n";
    return 0;
}
