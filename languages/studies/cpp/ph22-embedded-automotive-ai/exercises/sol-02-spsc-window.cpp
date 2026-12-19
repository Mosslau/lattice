// sol-02-spsc-window.cpp —— 练习 2 参考实现：SPSC 环形缓冲 + 滑窗统计（已实测）
// clang++ -std=c++20 -Wall -Wextra sol-02-spsc-window.cpp -o /tmp/ph22-sol02 && /tmp/ph22-sol02
#include <array>
#include <atomic>
#include <cassert>
#include <cstdint>
#include <cstdio>

namespace {

template <typename T, std::size_t Cap>
class Ring {
  static_assert((Cap & (Cap - 1)) == 0);

public:
  bool push(const T &v) {
    const auto head = head_.load(std::memory_order_relaxed);
    const auto tail = tail_.load(std::memory_order_acquire);
    if (head - tail == Cap) return false;
    buf_[head & (Cap - 1)] = v;
    head_.store(head + 1, std::memory_order_release);
    return true;
  }
  bool pop(T &out) {
    const auto tail = tail_.load(std::memory_order_relaxed);
    const auto head = head_.load(std::memory_order_acquire);
    if (tail == head) return false;
    out = buf_[tail & (Cap - 1)];
    tail_.store(tail + 1, std::memory_order_release);
    return true;
  }
  std::size_t size() const {
    return static_cast<std::size_t>(head_.load(std::memory_order_acquire) -
                                    tail_.load(std::memory_order_acquire));
  }

private:
  alignas(64) std::atomic<std::uint64_t> head_{0};
  alignas(64) std::atomic<std::uint64_t> tail_{0};
  std::array<T, Cap> buf_{};
};

} // namespace

int main() {
  Ring<double, 8> r;
  for (int i = 0; i < 8; ++i) assert(r.push(static_cast<double>(i)));
  assert(!r.push(99.0));
  assert(r.size() == 8);
  double v = 0;
  for (int i = 0; i < 4; ++i) {
    assert(r.pop(v) && v == static_cast<double>(i));
  }
  assert(r.size() == 4);
  assert(r.push(100.0));
  assert(r.size() == 5);
  // 窗口（当前队列内容）均值/最大值
  double sum = 0, mx = 0;
  std::size_t n = r.size();
  while (r.pop(v)) {
    sum += v;
    if (v > mx) mx = v;
  }
  assert(sum == 4 + 5 + 6 + 7 + 100);
  assert(mx == 100.0);
  assert(n == 5);
  std::printf("sum=%.1f max=%.1f n=%zu\n", sum, mx, n);
  std::printf("sol-02 OK\n");
  return 0;
}
