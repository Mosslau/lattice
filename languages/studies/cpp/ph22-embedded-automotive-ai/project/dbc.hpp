// dbc.hpp —— 极简 DBC 编解码：SP1 车速 / IGN 点火（ph22 project）
#pragma once

#include <array>
#include <cmath>
#include <cstdint>
#include <optional>
#include <span>

namespace ph22 {

using Frame = std::array<std::uint8_t, 8>;
using FrameView = std::span<const std::uint8_t, 8>;

constexpr std::uint32_t kSpeedId = 0x0B4;
constexpr std::uint32_t kIgnId = 0x1A0;

inline std::uint64_t get_be_bits(FrameView f, std::uint32_t start, std::uint32_t len) {
  std::uint64_t raw = 0;
  std::uint32_t p = start;
  for (std::uint32_t i = 0; i < len; ++i) {
    raw = (raw << 1) | ((f[p / 8] >> (p % 8)) & 1u);
    p = (p % 8 == 0u) ? p + 15u : p - 1u;
  }
  return raw;
}

inline void put_be_bits(Frame &f, std::uint32_t start, std::uint32_t len, std::uint64_t raw) {
  std::uint32_t p = start;
  for (std::uint32_t i = 0; i < len; ++i) {
    const std::uint8_t mask = static_cast<std::uint8_t>(1u << (p % 8));
    const std::uint64_t bit = (raw >> (len - 1 - i)) & 1u;
    if (bit) f[p / 8] |= mask;
    else f[p / 8] &= static_cast<std::uint8_t>(~mask);
    p = (p % 8 == 0u) ? p + 15u : p - 1u;
  }
}

inline bool encode_speed(double kmh, Frame &f) {
  f.fill(0);
  if (kmh < 0.0 || kmh > 250.0) return false;
  const auto raw = static_cast<std::uint64_t>(std::llround(kmh / 0.01));
  put_be_bits(f, 7, 16, raw & 0xFFFFu);
  return true;
}

inline std::optional<double> decode_speed(std::uint8_t bus, std::uint32_t id, FrameView f) {
  if (bus != 0 || id != kSpeedId) return std::nullopt;
  const double v = static_cast<double>(get_be_bits(f, 7, 16)) * 0.01;
  if (v > 250.0) return std::nullopt;
  return v;
}

inline bool encode_ign(bool on, Frame &f) {
  f.fill(0);
  put_be_bits(f, 7, 1, on ? 1u : 0u);
  return true;
}

inline std::optional<bool> decode_ign(std::uint8_t bus, std::uint32_t id, FrameView f) {
  if (bus != 0 || id != kIgnId) return std::nullopt;
  return get_be_bits(f, 7, 1) != 0u;
}

} // namespace ph22
