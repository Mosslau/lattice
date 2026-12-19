// ring.hpp —— SPSC 环形缓冲 + 滑窗统计（ph22 project）
#pragma once

#include <array>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <cstdint>

namespace ph22 {

template <typename T, std::size_t Cap>
  requires((Cap & (Cap - 1)) == 0 && Cap >= 2)
class SpscRing {
public:
  bool push(const T &v) {
    const auto head = head_.load(std::memory_order_relaxed);
    const auto tail = tail_.load(std::memory_order_acquire);
    if (head - tail == Cap) return false;
    slots_[head & (Cap - 1)] = v;
    head_.store(head + 1, std::memory_order_release);
    return true;
  }
  bool pop(T &out) {
    const auto tail = tail_.load(std::memory_order_relaxed);
    const auto head = head_.load(std::memory_order_acquire);
    if (tail == head) return false;
    out = slots_[tail & (Cap - 1)];
    tail_.store(tail + 1, std::memory_order_release);
    return true;
  }
  std::size_t size() const {
    return static_cast<std::size_t>(head_.load(std::memory_order_acquire) -
                                    tail_.load(std::memory_order_acquire));
  }
  bool empty() const { return size() == 0; }

  // 遍历当前内容（只读快照；教学单线程使用）
  template <typename Fn>
  void for_each(Fn &&fn) const {
    const auto head = head_.load(std::memory_order_acquire);
    const auto tail = tail_.load(std::memory_order_acquire);
    for (auto i = tail; i < head; ++i) fn(slots_[i & (Cap - 1)]);
  }

  void clear() {
    head_.store(0, std::memory_order_relaxed);
    tail_.store(0, std::memory_order_relaxed);
  }

private:
  alignas(64) std::atomic<std::uint64_t> head_{0};
  alignas(64) std::atomic<std::uint64_t> tail_{0};
  std::array<T, Cap> slots_{};
};

struct WindowStats {
  double mean = 0.0;
  double min = 0.0;
  double max = 0.0;
  double stddev = 0.0;
  std::size_t count = 0;
};

template <typename Ring>
WindowStats window_stats(const Ring &r) {
  WindowStats st;
  double sum = 0.0;
  double sum_sq = 0.0;
  r.for_each([&](double v) {
    if (st.count == 0) {
      st.min = st.max = v;
    } else {
      if (v < st.min) st.min = v;
      if (v > st.max) st.max = v;
    }
    sum += v;
    sum_sq += v * v;
    ++st.count;
  });
  if (st.count == 0) return st;
  st.mean = sum / static_cast<double>(st.count);
  const double var = sum_sq / static_cast<double>(st.count) - st.mean * st.mean;
  st.stddev = var > 0.0 ? std::sqrt(var) : 0.0;
  return st;
}

} // namespace ph22
