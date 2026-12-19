// sol-01-fixed-container.cpp —— 练习 1 参考实现：固定容量容器 + 寄存器字段（已实测）
// clang++ -std=c++20 -Wall -Wextra sol-01-fixed-container.cpp -o /tmp/ph22-sol01 && /tmp/ph22-sol01
#include <array>
#include <cassert>
#include <cstdint>
#include <cstdio>

namespace {

// 固定容量栈：无堆分配、容量编译期确定
template <typename T, std::size_t N>
class FixedStack {
public:
  bool push(const T &v) {
    if (size_ == N) return false;
    data_[size_++] = v;
    return true;
  }
  bool pop(T &out) {
    if (size_ == 0) return false;
    out = data_[--size_];
    return true;
  }
  std::size_t size() const { return size_; }
  bool empty() const { return size_ == 0; }

private:
  std::array<T, N> data_{};
  std::size_t size_ = 0;
};

struct Field {
  std::uint32_t shift;
  std::uint32_t width;
  constexpr std::uint32_t mask() const { return (1u << width) - 1u; }
  constexpr std::uint32_t get(std::uint32_t r) const { return (r >> shift) & mask(); }
  constexpr std::uint32_t set(std::uint32_t r, std::uint32_t v) const {
    return (r & ~(mask() << shift)) | ((v & mask()) << shift);
  }
};

} // namespace

int main() {
  FixedStack<int, 3> st;
  assert(st.empty());
  int out = 0;
  assert(!st.pop(out));
  assert(st.push(10) && st.push(20) && st.push(30));
  assert(!st.push(40));
  assert(st.size() == 3);
  assert(st.pop(out) && out == 30);
  assert(st.pop(out) && out == 20);
  assert(st.push(77));
  assert(st.pop(out) && out == 77);
  assert(st.pop(out) && out == 10);
  assert(st.empty());

  constexpr Field kDiv{2, 4};
  constexpr Field kEn{0, 1};
  static_assert(kDiv.mask() == 0xFu);
  std::uint32_t reg = 0;
  reg = kEn.set(reg, 1);
  reg = kDiv.set(reg, 0xAu);
  assert(kEn.get(reg) == 1 && kDiv.get(reg) == 0xAu && reg == 0x29u);
  reg = kDiv.set(reg, 3);
  assert(reg == 0x0Du);
  reg = kDiv.set(reg, 0xFF);
  assert(kDiv.get(reg) == 0xFu && kEn.get(reg) == 1);

  std::printf("reg=0x%08x size_after=%zu\n", reg, st.size());
  std::printf("sol-01 OK\n");
  return 0;
}
