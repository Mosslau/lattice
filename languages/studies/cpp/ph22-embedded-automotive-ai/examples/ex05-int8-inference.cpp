// ex05-int8-inference.cpp —— 端侧 INT8 量化推理与延迟测量（ph22 示例 5，已实测）
// 编译运行：
//   clang++ -std=c++20 -Wall -Wextra ex05-int8-inference.cpp -o /tmp/ph22-ex05 && /tmp/ph22-ex05
//
// 教学点：
//   ① 小模型推理包装：固定维度、std::array 静态存储、无堆分配；
//   ② 对称 INT8 量化 + int32 累加 + 反量化，与 FP32 结果对比误差；
//   ③ 用 steady_clock 测每次推理延迟（教学模型很小，延迟受测量开销影响，但方法可复现）；
//   ④ 实际 ONNX Runtime / TFLite 封装遵循同样接口形态：加载→设输入→Run→读输出。

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <numeric>

namespace {

constexpr std::size_t kIn = 16;
constexpr std::size_t kOut = 4;

using Vec = std::array<double, kIn>;
using Matrix = std::array<std::array<double, kIn>, kOut>;

struct QuantTensor {
  std::array<std::int8_t, kIn> q{};
  double scale{1.0};
};

QuantTensor quantize(const Vec &x) {
  QuantTensor t;
  double max_abs = 0.0;
  for (double v : x) max_abs = std::max(max_abs, std::fabs(v));
  t.scale = max_abs > 0.0 ? max_abs / 127.0 : 1.0;
  for (std::size_t i = 0; i < kIn; ++i) {
    long q = std::lround(x[i] / t.scale);
    q = std::clamp(q, -127L, 127L);
    t.q[i] = static_cast<std::int8_t>(q);
  }
  return t;
}

class QuantLinear {
public:
  QuantLinear(const Matrix &weights, const Vec &bias) : bias_(bias) {
    for (std::size_t o = 0; o < kOut; ++o) {
      double m = 0.0;
      for (double w : weights[o]) m = std::max(m, std::fabs(w));
      scales_[o] = m > 0.0 ? m / 127.0 : 1.0;
      for (std::size_t i = 0; i < kIn; ++i) {
        long q = std::lround(weights[o][i] / scales_[o]);
        weights_[o][i] = static_cast<std::int8_t>(std::clamp(q, -127L, 127L));
      }
    }
  }

  std::array<double, kOut> infer(const QuantTensor &x) const {
    std::array<double, kOut> y{};
    for (std::size_t o = 0; o < kOut; ++o) {
      std::int32_t acc = 0;
      for (std::size_t i = 0; i < kIn; ++i) {
        acc += static_cast<std::int32_t>(x.q[i]) * weights_[o][i];
      }
      y[o] = static_cast<double>(acc) * x.scale * scales_[o] + bias_[o];
    }
    return y;
  }

private:
  std::array<std::array<std::int8_t, kIn>, kOut> weights_{};
  std::array<double, kOut> scales_{};
  Vec bias_{};
};

std::array<double, kOut> float_infer(const Matrix &w, const Vec &bias, const Vec &x) {
  std::array<double, kOut> y{};
  for (std::size_t o = 0; o < kOut; ++o) {
    for (std::size_t i = 0; i < kIn; ++i) y[o] += w[o][i] * x[i];
    y[o] += bias[o];
  }
  return y;
}

} // namespace

int main() {
  Matrix w{};
  Vec bias{}, x{};
  for (std::size_t o = 0; o < kOut; ++o) {
    for (std::size_t i = 0; i < kIn; ++i) {
      w[o][i] = static_cast<double>((static_cast<int>((o * 31 + i * 17) % 21)) - 10) / 10.0;
    }
    bias[o] = static_cast<double>(static_cast<int>(o) - 1) * 0.1;
  }
  for (std::size_t i = 0; i < kIn; ++i) {
    x[i] = static_cast<double>(static_cast<int>((i * 13) % 17) - 8) / 8.0;
  }

  const QuantTensor qx = quantize(x);
  QuantLinear layer(w, bias);
  const auto yq = layer.infer(qx);
  const auto yf = float_infer(w, bias, x);
  double max_err = 0.0;
  std::printf("outputs (int8 vs fp32):\n");
  for (std::size_t o = 0; o < kOut; ++o) {
    const double err = std::fabs(yq[o] - yf[o]);
    max_err = std::max(max_err, err);
    std::printf("  out[%zu] int8=%8.5f fp32=%8.5f abs_err=%.5f\n", o, yq[o], yf[o], err);
  }
  std::printf("max_abs_err=%.5f\n", max_err);

  constexpr int kIters = 20000;
  std::array<double, kOut> sink{};
  const auto t0 = std::chrono::steady_clock::now();
  for (int i = 0; i < kIters; ++i) {
    const auto y = layer.infer(qx);
    sink[0] += y[0]; // 防止编译器消除循环（只取一个输出）
  }
  const auto t1 = std::chrono::steady_clock::now();
  const double us = std::chrono::duration<double, std::micro>(t1 - t0).count() / kIters;
  std::printf("latency: %.3f us/infer over %d iters (sink=%.3f)\n", us, kIters, sink[0]);
  return max_err < 0.05 ? 0 : 1;
}
