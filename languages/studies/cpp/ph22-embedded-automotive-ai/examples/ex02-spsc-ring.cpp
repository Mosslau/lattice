// ex02-spsc-ring.cpp —— 无锁 SPSC 环形缓冲 + 滑窗特征（ph22 示例 2，已实测）
// 编译运行：
//   clang++ -std=c++20 -Wall -Wextra ex02-spsc-ring.cpp -o /tmp/ph22-ex02 && /tmp/ph22-ex02
//
// 教学点：
//   ① 单生产者单消费者（SPSC）队列只需两个原子索引：生产者写 head、消费者写 tail；
//   ② release 写 + acquire 读建立 happens-before：数据写入对消费者可见；
//   ③ 容量取 2 的幂，用 & (cap-1) 定位槽位；缓存行对齐减少伪共享；
//   ④ 用固定窗口计算均值/最值，实时流不受分配与锁抖动影响。

#include <array>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>

namespace {

template <typename T, std::size_t Cap>
  requires((Cap & (Cap - 1)) == 0 && Cap >= 2)
class SpscRing {
public:
  static_assert((Cap & (Cap - 1)) == 0, "容量必须是 2 的幂");
  bool push(const T &value) {
    const std::uint64_t head = head_.load(std::memory_order_relaxed);
    const std::uint64_t tail = tail_.load(std::memory_order_acquire);
    if (head - tail == Cap) return false;
    slots_[head & kMask] = value;
    head_.store(head + 1, std::memory_order_release);
    return true;
  }
  bool pop(T &out) {
    const std::uint64_t tail = tail_.load(std::memory_order_relaxed);
    const std::uint64_t head = head_.load(std::memory_order_acquire);
    if (tail == head) return false;
    out = slots_[tail & kMask];
    tail_.store(tail + 1, std::memory_order_release);
    return true;
  }
  std::uint64_t size() const {
    return head_.load(std::memory_order_acquire) - tail_.load(std::memory_order_acquire);
  }

private:
  static constexpr std::uint64_t kMask = Cap - 1;
  alignas(64) std::atomic<std::uint64_t> head_{0};
  alignas(64) std::atomic<std::uint64_t> tail_{0};
  std::array<T, Cap> slots_{};
};

struct Window {
  double sum = 0.0;
  double min = 0.0;
  double max = 0.0;
  std::size_t count = 0;
  bool empty() const { return count == 0; }
};

template <std::size_t Win>
Window summarize(const std::array<double, Win> &buf, std::size_t used) {
  Window w;
  if (used == 0) return w;
  w.min = w.max = buf[0];
  for (std::size_t i = 0; i < used; ++i) {
    w.sum += buf[i];
    if (buf[i] < w.min) w.min = buf[i];
    if (buf[i] > w.max) w.max = buf[i];
  }
  w.count = used;
  return w;
}

} // namespace

int main() {
  SpscRing<double, 8> ring;
  for (int i = 0; i < 12; ++i) {
    const bool ok = ring.push(static_cast<double>(i));
    std::printf("push %2d -> %s size=%llu\n", i, ok ? "OK" : "FULL",
                static_cast<unsigned long long>(ring.size()));
  }
  double v = 0.0;
  int popped = 0;
  while (ring.pop(v)) {
    ++popped;
    if (popped <= 2 || popped == 8) std::printf("pop %d -> %.1f\n", popped, v);
  }
  if (popped != 8 || ring.pop(v)) return 1;

  // 滑窗：每 4 个样本算一次均值/最值
  std::array<double, 4> win{};
  std::size_t used = 0, pos = 0;
  const std::array<double, 8> stream{10, 12, 11, 15, 14, 18, 20, 17};
  for (std::size_t i = 0; i < stream.size(); ++i) {
    win[pos] = stream[i];
    pos = (pos + 1) % win.size();
    if (used < win.size()) ++used;
    const Window w = summarize(win, used);
    if (i >= 3) {
      std::printf("t=%zu x=%.1f mean=%.3f min=%.1f max=%.1f\n", i, stream[i],
                  w.sum / static_cast<double>(w.count), w.min, w.max);
    }
  }
  return 0;
}
