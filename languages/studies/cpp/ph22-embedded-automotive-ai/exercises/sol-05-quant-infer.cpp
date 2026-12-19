// sol-05-quant-infer.cpp —— 练习 5 参考实现：INT8 量化推理 + 误差对比（已实测）
// clang++ -std=c++20 -Wall -Wextra sol-05-quant-infer.cpp -o /tmp/ph22-sol05 && /tmp/ph22-sol05
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstdio>

namespace {

constexpr std::size_t kIn = 8;
constexpr std::size_t kOut = 3;
using Vec = std::array<double, kIn>;
using Mat = std::array<std::array<double, kIn>, kOut>;
using QVec = std::array<std::int8_t, kIn>;
using QMat = std::array<std::array<std::int8_t, kIn>, kOut>;

struct Quant {
  double scale;
};

double max_abs(const Vec &x) {
  double m = 0;
  for (double v : x) m = std::max(m, std::fabs(v));
  return m;
}

QVec quantize(const Vec &x, Quant &q) {
  q.scale = max_abs(x) > 0 ? max_abs(x) / 127.0 : 1.0;
  QVec out{};
  for (std::size_t i = 0; i < kIn; ++i) {
    long v = std::lround(x[i] / q.scale);
    out[i] = static_cast<std::int8_t>(std::clamp(v, -127L, 127L));
  }
  return out;
}

std::array<double, kOut> infer(const QMat &w, const std::array<Quant, kOut> &wq,
                               const QVec &x, const Quant &xq,
                               const Vec &bias) {
  std::array<double, kOut> y{};
  for (std::size_t o = 0; o < kOut; ++o) {
    std::int32_t acc = 0;
    for (std::size_t i = 0; i < kIn; ++i) {
      acc += static_cast<std::int32_t>(w[o][i]) * x[i];
    }
    y[o] = static_cast<double>(acc) * xq.scale * wq[o].scale + bias[o];
  }
  return y;
}

} // namespace

int main() {
  const Vec x{0.2, -0.5, 0.8, 1.2, -1.0, 0.3, 0.0, -0.7};
  const Vec bias{0.1, -0.1, 0.0};
  const Mat w{{
      {0.10, -0.20, 0.30, 0.40, -0.15, 0.05, 0.25, -0.30},
      {-0.30, 0.10, 0.20, -0.25, 0.35, 0.15, -0.05, 0.40},
      {0.05, 0.05, -0.10, 0.10, -0.05, 0.20, -0.15, 0.25},
  }};

  Quant xq;
  const QVec qx = quantize(x, xq);
  QMat qw{};
  std::array<Quant, kOut> wq{};
  for (std::size_t o = 0; o < kOut; ++o) {
    Vec row = w[o];
    qw[o] = quantize(row, wq[o]);
  }
  const auto yq = infer(qw, wq, qx, xq, bias);

  bool ok = true;
  for (std::size_t o = 0; o < kOut; ++o) {
    double ref = bias[o];
    for (std::size_t i = 0; i < kIn; ++i) ref += w[o][i] * x[i];
    const double err = std::fabs(yq[o] - ref);
    std::printf("out[%zu] int8=%.5f fp32=%.5f err=%.5f\n", o, yq[o], ref, err);
    if (err > 0.01 * (std::fabs(ref) + 1.0)) ok = false;
  }
  assert(ok);
  assert(qx[3] == 127);
  assert(std::abs(xq.scale - 1.2 / 127.0) < 1e-12);
  std::printf("sol-05 OK\n");
  return 0;
}
