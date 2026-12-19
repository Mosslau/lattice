// ex03-can-dbc-codec.cpp —— CAN/DBC 信号编解码（C++20 std::span + constexpr 表，ph22 示例 3，已实测）
// 编译运行：
//   clang++ -std=c++20 -Wall -Wextra ex03-can-dbc-codec.cpp -o /tmp/ph22-ex03 && /tmp/ph22-ex03
//
// 教学点：
//   ① 用 std::span<const std::uint8_t, 8> 表达固定 8 字节帧视图（不拥有、不拷贝）；
//   ② 用 constexpr 表描述信号（start_bit / length / byte order / factor / offset / 范围）；
//   ③ 按 (bus, id) 查表，Motorola 锯齿位号与小端 Intel 位号双向编解码；
//   ④ 越界/错总线返回 std::optional 的 nullopt，而不是哨兵值或异常。

#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <optional>
#include <span>
#include <string_view>

namespace {

struct Message {
  std::string_view name;
  std::uint8_t bus;
  std::uint32_t id;
};

struct Signal {
  std::string_view name;
  std::size_t msg_index;
  std::uint32_t start_bit;
  std::uint32_t length;
  bool big_endian;
  bool is_signed;
  double factor;
  double offset;
  double min;
  double max;
};

constexpr std::array<Message, 3> kMessages{{
    {"VSC1F01", 0, 0x0AA},
    {"BODY_0AA", 1, 0x0AA},
    {"VSC1S03", 0, 0x0B4},
}};

constexpr std::array<Signal, 6> kSignals{{
    {"VXFL", 0, 7, 16, true, false, 0.01, 0.0, 0.0, 300.0},
    {"VXFR", 0, 23, 16, true, false, 0.01, 0.0, 0.0, 300.0},
    {"VXRL", 0, 39, 16, true, false, 0.01, 0.0, 0.0, 300.0},
    {"VXRR", 0, 55, 16, true, false, 0.01, 0.0, 0.0, 300.0},
    {"DOOR_OPEN", 1, 7, 1, true, false, 1.0, 0.0, 0.0, 1.0},
    {"SP1", 2, 7, 16, true, false, 0.01, 0.0, 0.0, 250.0},
}};

using Frame = std::array<std::uint8_t, 8>;
using FrameView = std::span<const std::uint8_t, 8>;

std::optional<std::size_t> find_message(std::uint8_t bus, std::uint32_t id) {
  for (std::size_t i = 0; i < kMessages.size(); ++i) {
    if (kMessages[i].bus == bus && kMessages[i].id == id) return i;
  }
  return std::nullopt;
}

std::uint64_t extract_raw(FrameView frame, const Signal &s) {
  std::uint64_t raw = 0;
  if (s.big_endian) {
    std::uint32_t p = s.start_bit;
    for (std::uint32_t i = 0; i < s.length; ++i) {
      raw = (raw << 1) | ((frame[p / 8] >> (p % 8)) & 1u);
      p = (p % 8 == 0u) ? p + 15u : p - 1u;
    }
  } else {
    for (std::uint32_t i = 0; i < s.length; ++i) {
      const std::uint32_t p = s.start_bit + i;
      raw |= static_cast<std::uint64_t>((frame[p / 8] >> (p % 8)) & 1u) << i;
    }
  }
  return raw;
}

void insert_raw(Frame &frame, const Signal &s, std::uint64_t raw) {
  if (s.big_endian) {
    std::uint32_t p = s.start_bit;
    for (std::uint32_t i = 0; i < s.length; ++i) {
      const std::uint64_t bit = (raw >> (s.length - 1 - i)) & 1u;
      const std::uint8_t mask = static_cast<std::uint8_t>(1u << (p % 8));
      if (bit) frame[p / 8] |= mask;
      else frame[p / 8] &= static_cast<std::uint8_t>(~mask);
      p = (p % 8 == 0u) ? p + 15u : p - 1u;
    }
  } else {
    for (std::uint32_t i = 0; i < s.length; ++i) {
      const std::uint32_t p = s.start_bit + i;
      const std::uint64_t bit = (raw >> i) & 1u;
      const std::uint8_t mask = static_cast<std::uint8_t>(1u << (p % 8));
      if (bit) frame[p / 8] |= mask;
      else frame[p / 8] &= static_cast<std::uint8_t>(~mask);
    }
  }
}

std::optional<double> decode(FrameView frame, const Signal &s) {
  const std::uint64_t raw = extract_raw(frame, s);
  std::int64_t sraw = static_cast<std::int64_t>(raw);
  if (s.is_signed && s.length < 64 && (raw & (1ULL << (s.length - 1)))) {
    sraw = static_cast<std::int64_t>(raw | (~0ULL << s.length));
  }
  const double value = static_cast<double>(sraw) * s.factor + s.offset;
  if (value < s.min || value > s.max) return std::nullopt;
  return value;
}

bool encode(Frame &frame, const Signal &s, double value) {
  if (value < s.min || value > s.max) return false;
  const long long r = std::llround((value - s.offset) / s.factor);
  const std::uint64_t mask =
      s.length == 64 ? ~0ULL : ((1ULL << s.length) - 1ULL);
  insert_raw(frame, s, static_cast<std::uint64_t>(r) & mask);
  return true;
}

void print_hex(FrameView f) {
  for (std::size_t i = 0; i < f.size(); ++i) std::printf("%02X%s", f[i], i == 7 ? "" : " ");
}

} // namespace

int main() {
  Frame frame{};
  if (!encode(frame, kSignals[5], 36.5)) return 1; // SP1
  const auto sp1 = decode(frame, kSignals[5]);
  const auto wrong_bus = find_message(1, 0x0B4);
  std::printf("SP1 frame: ");
  print_hex(frame);
  std::printf(" -> %.2f km/h, wrong_bus_found=%d\n", sp1.value_or(-1.0),
              wrong_bus.has_value() ? 1 : 0);
  if (!sp1 || std::fabs(*sp1 - 36.5) > 1e-9 || wrong_bus) return 1;

  // 四轮轮速往返
  Frame wheels{};
  const std::array<double, 4> speeds{32.4, 32.5, 31.9, 32.2};
  for (std::size_t i = 0; i < 4; ++i) {
    if (!encode(wheels, kSignals[i], speeds[i])) return 1;
  }
  std::printf("wheels frame: ");
  print_hex(wheels);
  std::printf("\n");
  bool ok = true;
  for (std::size_t i = 0; i < 4; ++i) {
    const auto v = decode(wheels, kSignals[i]);
    std::printf("  %-4s %.2f (expect %.2f)\n", kSignals[i].name.data(),
                v.value_or(-1.0), speeds[i]);
    if (!v || std::fabs(*v - speeds[i]) > 1e-9) ok = false;
  }

  // 同 ID 不同总线：bus 0 四轮轮速，bus 1 车门
  Frame door{};
  if (!encode(door, kSignals[4], 1.0)) return 1;
  const auto door_val = decode(door, kSignals[4]);
  const auto m0 = find_message(0, 0x0AA);
  const auto m1 = find_message(1, 0x0AA);
  std::printf("same id 0x0AA: bus0=%s bus1=%s door=%.0f\n",
              m0 ? kMessages[*m0].name.data() : "(none)",
              m1 ? kMessages[*m1].name.data() : "(none)", door_val.value_or(-1.0));

  // 越界
  Frame bad{};
  const bool out_of_range = encode(bad, kSignals[5], 300.0);
  std::printf("encode 300 km/h accepted=%d\n", out_of_range ? 1 : 0);
  if (out_of_range) ok = false;
  std::printf("status: %s\n", ok ? "OK" : "FAIL");
  return ok ? 0 : 1;
}
