// quant.hpp —— 固定 INT8 线性打分模型（ph22 project）
#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

namespace ph22 {

constexpr std::size_t kFeatDim = 4;
inline constexpr std::array<std::int8_t, kFeatDim> kModelW{20, -15, 45, 90};
inline constexpr double kAlertThreshold = 15.0;

// 输入：窗口均值速度、标准差、最大速度、相邻速度变化
inline double quant_score(const std::array<double, kFeatDim> &feat, bool *alert = nullptr) {
  double max_abs = 0.0;
  for (double v : feat) max_abs = std::max(max_abs, std::fabs(v));
  const double scale = max_abs > 0.0 ? max_abs / 127.0 : 1.0;
  std::array<std::int8_t, kFeatDim> q{};
  for (std::size_t i = 0; i < kFeatDim; ++i) {
    const long v = std::lround(feat[i] / scale);
    q[i] = static_cast<std::int8_t>(std::clamp(v, -127L, 127L));
  }
  std::int32_t acc = 0;
  for (std::size_t i = 0; i < kFeatDim; ++i) {
    acc += static_cast<std::int32_t>(q[i]) * kModelW[i];
  }
  const double score = static_cast<double>(acc) * scale / 127.0;
  if (alert != nullptr) *alert = score > kAlertThreshold;
  return score;
}

} // namespace ph22
