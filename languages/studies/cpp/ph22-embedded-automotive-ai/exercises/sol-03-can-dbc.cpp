// sol-03-can-dbc.cpp —— 练习 3 参考实现：CAN/DBC 编解码（已实测）
// clang++ -std=c++20 -Wall -Wextra sol-03-can-dbc.cpp -o /tmp/ph22-sol03 && /tmp/ph22-sol03
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <optional>
#include <span>
#include <string_view>

namespace {

struct Signal {
  std::uint8_t bus;
  std::uint16_t id;
  const char *name;
  std::uint32_t start;
  std::uint32_t length;
  bool big_endian;
  bool is_signed;
  double factor;
  double offset;
  double min;
  double max;
};

constexpr Signal kSp1{0, 0x0B4, "SP1", 7, 16, true, false, 0.01, 0.0, 0.0, 250.0};
constexpr Signal kTorq{0, 0x0B4, "TORQ", 32, 12, false, true, 0.5, -20.0, -100.0, 100.0};
constexpr Signal kDoor{1, 0x0B4, "DOOR", 7, 1, true, false, 1.0, 0.0, 0.0, 1.0};

using Frame = std::array<std::uint8_t, 8>;
using View = std::span<const std::uint8_t, 8>;

std::uint64_t get_raw(View f, const Signal &s) {
  std::uint64_t raw = 0;
  if (s.big_endian) {
    std::uint32_t p = s.start;
    for (std::uint32_t i = 0; i < s.length; ++i) {
      raw = (raw << 1) | ((f[p / 8] >> (p % 8)) & 1u);
      p = (p % 8 == 0) ? p + 15 : p - 1;
    }
  } else {
    for (std::uint32_t i = 0; i < s.length; ++i) {
      const std::uint32_t p = s.start + i;
      raw |= static_cast<std::uint64_t>((f[p / 8] >> (p % 8)) & 1u) << i;
    }
  }
  return raw;
}

void put_raw(Frame &f, const Signal &s, std::uint64_t raw) {
  if (s.big_endian) {
    std::uint32_t p = s.start;
    for (std::uint32_t i = 0; i < s.length; ++i) {
      const auto mask = static_cast<std::uint8_t>(1u << (p % 8));
      const auto bit = (raw >> (s.length - 1 - i)) & 1u;
      if (bit) f[p / 8] |= mask;
      else f[p / 8] &= static_cast<std::uint8_t>(~mask);
      p = (p % 8 == 0) ? p + 15 : p - 1;
    }
  } else {
    for (std::uint32_t i = 0; i < s.length; ++i) {
      const std::uint32_t p = s.start + i;
      const auto mask = static_cast<std::uint8_t>(1u << (p % 8));
      const auto bit = (raw >> i) & 1u;
      if (bit) f[p / 8] |= mask;
      else f[p / 8] &= static_cast<std::uint8_t>(~mask);
    }
  }
}

std::optional<double> decode(View f, const Signal &s) {
  const auto raw = get_raw(f, s);
  std::int64_t sr = static_cast<std::int64_t>(raw);
  if (s.is_signed && s.length < 64 && (raw & (1ULL << (s.length - 1)))) {
    sr = static_cast<std::int64_t>(raw | (~0ULL << s.length));
  }
  const double v = static_cast<double>(sr) * s.factor + s.offset;
  if (v < s.min || v > s.max) return std::nullopt;
  return v;
}

bool encode(Frame &f, const Signal &s, double v) {
  if (v < s.min || v > s.max) return false;
  const auto raw = static_cast<std::uint64_t>(
      std::llround((v - s.offset) / s.factor));
  const std::uint64_t mask =
      s.length == 64 ? ~0ULL : ((1ULL << s.length) - 1ULL);
  put_raw(f, s, raw & mask);
  return true;
}

bool match(const Signal &s, std::uint8_t bus, std::uint16_t id, const char *name) {
  return s.bus == bus && s.id == id && std::string_view(s.name) == name;
}

} // namespace

int main() {
  Frame f{0x0C, 0x1C, 0, 0, 0, 0, 0, 0};
  const auto sp = decode(f, kSp1);
  assert(sp && std::fabs(*sp - 31.0) < 1e-9);

  f.fill(0);
  assert(encode(f, kSp1, 88.25));
  assert(encode(f, kTorq, -35.5));
  const auto a = decode(f, kSp1);
  const auto b = decode(f, kTorq);
  assert(a && std::fabs(*a - 88.25) < 1e-9);
  assert(b && std::fabs(*b + 35.5) < 1e-9);

  assert(!encode(f, kSp1, 300.0));
  assert(!encode(f, kTorq, 200.0));
  assert(!match(kSp1, 1, 0x0B4, "SP1"));
  assert(match(kDoor, 1, 0x0B4, "DOOR"));

  Frame d{};
  assert(encode(d, kDoor, 1.0));
  const auto door = decode(d, kDoor);
  assert(door && *door == 1.0);
  std::printf("sp1=%.2f torq=%.2f door=%.0f\n", *a, *b, *door);
  std::printf("sol-03 OK\n");
  return 0;
}
