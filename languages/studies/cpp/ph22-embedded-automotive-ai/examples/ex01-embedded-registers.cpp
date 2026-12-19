// ex01-embedded-registers.cpp —— 嵌入式 C++：volatile 寄存器、静态分配与编译期常量（ph22 示例 1，已实测）
// 编译运行：
//   clang++ -std=c++20 -Wall -Wextra ex01-embedded-registers.cpp -o /tmp/ph22-ex01 && /tmp/ph22-ex01
//
// 教学点：
//   ① std::array<volatile uint32_t, N> 把 MMIO 寄存器块表达为固定大小、无堆分配的类型；
//   ② static_assert 在编译期钉死布局与位宽；
//   ③ 用 constexpr 描述寄存器字段（掩码 + 位移），运行期只做纯位操作；
//   ④ C++ 的 RAII 可以包住“配置完恢复现场”的资源（这里用一个 ScopedRegister 演示）。

#include <array>
#include <cstdint>
#include <cstdio>

namespace {

constexpr std::size_t kRegCount = 4; // CTRL / STATUS / INT_EN / INT_FLAG
struct Field {
  std::uint32_t shift;
  std::uint32_t width;
  constexpr std::uint32_t mask() const { return (1u << width) - 1u; }
  constexpr std::uint32_t get(std::uint32_t reg) const { return (reg >> shift) & mask(); }
  constexpr std::uint32_t place(std::uint32_t value) const {
    return (value & mask()) << shift;
  }
};

struct CtrlFields {
  static constexpr Field kEnable{0, 1};
  static constexpr Field kDiv{2, 4};
  static constexpr Field kThreshold{8, 8};
};

using RegisterBlock = std::array<volatile std::uint32_t, kRegCount>;
static_assert(sizeof(std::uint32_t) == 4);
static_assert(sizeof(RegisterBlock) == kRegCount * 4);
static_assert(CtrlFields::kDiv.get(0xFFFFFFFFu) == 0xFu);

class ScopedEnable {
public:
  explicit ScopedEnable(volatile std::uint32_t &ctrl) : ctrl_(ctrl), saved_(ctrl) {
    ctrl_ = (ctrl_ & ~CtrlFields::kEnable.place(1u)) | CtrlFields::kEnable.place(1u);
  }
  ~ScopedEnable() { ctrl_ = saved_; }
  ScopedEnable(const ScopedEnable &) = delete;
  ScopedEnable &operator=(const ScopedEnable &) = delete;

private:
  volatile std::uint32_t &ctrl_;
  std::uint32_t saved_;
};

std::uint32_t write_field(std::uint32_t reg, Field f, std::uint32_t value) {
  return (reg & ~(f.mask() << f.shift)) | f.place(value);
}

} // namespace

int main() {
  RegisterBlock regs{};
  volatile std::uint32_t &ctrl = regs[0];

  ctrl = write_field(ctrl, CtrlFields::kDiv, 3);
  ctrl = write_field(ctrl, CtrlFields::kThreshold, 64);
  std::printf("before enable: ctrl=0x%08x div=%u thresh=%u\n", ctrl,
              CtrlFields::kDiv.get(ctrl), CtrlFields::kThreshold.get(ctrl));

  {
    ScopedEnable en(ctrl);
    std::printf("scoped enable: ctrl=0x%08x enable=%u\n", ctrl,
                CtrlFields::kEnable.get(ctrl));
  }
  std::printf("after scope:   ctrl=0x%08x enable=%u div=%u\n", ctrl,
              CtrlFields::kEnable.get(ctrl), CtrlFields::kDiv.get(ctrl));

  // 只改一个字段不误伤其它位
  ctrl = write_field(ctrl, CtrlFields::kDiv, 0);
  std::printf("div cleared:   ctrl=0x%08x thresh=%u\n", ctrl,
              CtrlFields::kThreshold.get(ctrl));

  const bool ok = CtrlFields::kDiv.get(ctrl) == 0 &&
                  CtrlFields::kThreshold.get(ctrl) == 64 &&
                  CtrlFields::kEnable.get(ctrl) == 0;
  return ok ? 0 : 1;
}
