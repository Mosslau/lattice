// main.cpp —— edge_runtime：车端运行平台原型（CAN 解码 → 滑窗特征 → INT8 推理 → OTA/遥测）
//
// ph22 project（C++ 嵌入式、车载与端侧 AI 工程阶段综合项目）
//   make        构建到 /tmp/ph22-proj/edge_runtime
//   make test   运行自测（退出码 0）
//   make demo   运行合成流水线演示
//   make clean  清理 /tmp 产物

#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

#include "dbc.hpp"
#include "ota.hpp"
#include "quant.hpp"
#include "ring.hpp"
#include "telemetry.hpp"

namespace {

using namespace ph22;

struct Trip {
  int id = 0;
  double start = 0.0;
  double end = 0.0;
  double distance_km = 0.0;
  double max_speed = 0.0;
  int rapid_accel = 0;
  std::string dtc;
};

struct TripTracker {
  bool running = false;
  int next_id = 1;
  double prev_t = 0.0;
  double prev_speed = 0.0;
  bool prev_ign = false;
  bool have_prev = false;
  Trip cur;
  std::vector<Trip> done;

  void begin(double t) {
    running = true;
    cur = Trip{};
    cur.id = next_id++;
    cur.start = t;
  }
  void finish(double t) {
    if (!running) return;
    cur.end = t;
    done.push_back(cur);
    running = false;
  }
  void step(double t, double speed, bool ign, const char *dtc) {
    if (!running && ign) begin(t);
    if (running && prev_ign && have_prev) {
      const double dt = t - prev_t;
      if (dt > 0.0) {
        cur.distance_km += 0.5 * (prev_speed + speed) * (dt / 3600.0);
        const double acc = ((speed - prev_speed) / 3.6) / dt;
        if (acc > 3.0) ++cur.rapid_accel;
      }
      if (speed > cur.max_speed) cur.max_speed = speed;
      if (dtc != nullptr && cur.dtc.empty()) cur.dtc = dtc;
    }
    if (running && !ign) finish(t);
    prev_t = t;
    prev_speed = speed;
    prev_ign = ign;
    have_prev = true;
  }
};

int run_tests() {
  std::printf("== 自测 ==\n");
  // 1) SPSC ring + window
  SpscRing<double, 8> ring;
  for (int i = 0; i < 8; ++i) assert(ring.push(static_cast<double>(i)));
  assert(!ring.push(99.0));
  double v = 0.0;
  for (int i = 0; i < 4; ++i) assert(ring.pop(v) && v == static_cast<double>(i));
  const auto st = window_stats(ring);
  assert(st.count == 4 && std::fabs(st.mean - 5.5) < 1e-9);
  assert(st.min == 4.0 && st.max == 7.0);
  std::printf("  [1] spsc/window OK (mean=%.2f max=%.1f)\n", st.mean, st.max);

  // 2) DBC
  Frame f{};
  assert(encode_speed(36.5, f));
  const auto sp = decode_speed(0, kSpeedId, f);
  assert(sp && std::fabs(*sp - 36.5) < 1e-9);
  assert(!decode_speed(1, kSpeedId, f));
  assert(!encode_speed(300.0, f));
  Frame fi{};
  assert(encode_ign(true, fi));
  const auto ign = decode_ign(0, kIgnId, fi);
  assert(ign && *ign);
  std::printf("  [2] dbc codec OK (speed=%.2f)\n", *sp);

  // 3) quant
  const std::array<double, kFeatDim> feat{30.0, 8.0, 55.0, 3.5};
  bool alert = false;
  const double score = quant_score(feat, &alert);
  assert(score > 0.0 && alert);
  std::printf("  [3] quant score OK (score=%.4f alert=%d)\n", score, alert ? 1 : 0);

  // 4) OTA
  OtaClient ota("v1.0.0");
  assert(ota.apply({"v1.1.0", 1, 1, true, true, true}) == OtaState::kActivated);
  assert(ota.current() == "v1.1.0" && ota.previous() == "v1.0.0");
  assert(ota.apply({"v1.2.0", 2, 2, true, true, false}) == OtaState::kRolledBack);
  assert(ota.current() == "v1.1.0");
  assert(ota.apply({"v1.3.0", 3, 4, true, true, true}) == OtaState::kRejected);
  std::printf("  [4] ota state machine OK (active=%s)\n", ota.current().c_str());

  // 5) telemetry
  TelemetryQueue q(4, 1);
  assert(q.enqueue(ClockQuality::kSynced, {{1, 32.4}}) == 1);
  assert(q.enqueue(ClockQuality::kUnsynced, {{1, 33.0}}) == 2);
  assert(q.flush(false).first == 0);
  assert(q.pending() == 2);
  const auto flushed = q.flush(true);
  assert(flushed.first == 2 && flushed.second == 2);
  assert(q.sent_seqs() == std::vector<std::uint64_t>({1, 2}));
  for (int i = 0; i < 6; ++i) q.enqueue(ClockQuality::kSynced, {});
  assert(q.pending() == 4 && q.dropped() == 2);
  std::printf("  [5] telemetry queue OK (sent=%zu dropped=%llu)\n", flushed.first,
              static_cast<unsigned long long>(q.dropped()));

  std::printf("  ph22-project OK\n");
  return 0;
}

struct ScriptSample {
  double speed;
  bool ignition;
  const char *dtc;
};

int run_demo() {
  const std::vector<ScriptSample> script{
      {0.0, false, nullptr}, {0.0, true, nullptr},  {12.0, true, nullptr},
      {40.0, true, nullptr}, {42.0, true, nullptr},  {40.0, true, "P0301"},
      {35.0, true, nullptr}, {20.0, true, nullptr}, {0.0, true, nullptr},
      {0.0, false, nullptr}, {0.0, false, "P0420"}, {0.0, true, nullptr},
      {8.0, true, nullptr},  {25.0, true, nullptr}, {35.0, true, nullptr},
      {45.0, true, nullptr}, {48.0, true, nullptr}, {42.0, true, nullptr},
      {20.0, true, nullptr}, {0.0, true, nullptr},  {0.0, false, nullptr},
  };

  std::printf("== edge_runtime demo（车端运行平台原型）==\n");
  SpscRing<double, 8> ring;
  TripTracker trips;
  int alerts = 0;
  double prev_speed = 0.0;

  for (std::size_t i = 0; i < script.size(); ++i) {
    const auto &s = script[i];
    Frame speed_frame{}, ign_frame{};
    if (!encode_speed(s.speed, speed_frame) || !encode_ign(s.ignition, ign_frame)) return 1;
    const auto speed_opt = decode_speed(0, kSpeedId, speed_frame);
    const auto ign_opt = decode_ign(0, kIgnId, ign_frame);
    if (!speed_opt || !ign_opt) return 1;
    const double speed = *speed_opt;
    const bool ign = *ign_opt;

    trips.step(static_cast<double>(i), speed, ign, s.dtc);
    if (!ign) {
      ring.clear();
      prev_speed = 0.0;
    } else {
      if (!ring.push(speed)) {
        double drop = 0.0;
        ring.pop(drop);
        ring.push(speed);
      }
      const WindowStats w = window_stats(ring);
      const std::array<double, kFeatDim> feat{w.mean, w.stddev, w.max,
                                              std::fabs(speed - prev_speed)};
      bool alert = false;
      const double score = quant_score(feat, &alert);
      if (alert) ++alerts;
      if (i < 12) {
        std::printf("t=%2zu speed=%5.1f | win mean=%5.1f std=%4.1f max=%5.1f | score=%6.3f alert=%d\n",
                    i, speed, w.mean, w.stddev, w.max, score, alert ? 1 : 0);
      }
    }
    prev_speed = speed;
  }
  trips.finish(static_cast<double>(script.size()));

  std::printf("\n-- 行程汇总（%zu 段）--\n", trips.done.size());
  for (const auto &t : trips.done) {
    std::printf("trip#%d  %.0f→%.0f s  里程=%.4f km  最高=%.1f km/h  急加速=%d  DTC=%s\n",
                t.id, t.start, t.end, t.distance_km, t.max_speed, t.rapid_accel,
                t.dtc.empty() ? "(none)" : t.dtc.c_str());
  }
  if (trips.done.size() != 2 || trips.done[0].dtc != "P0301" || alerts == 0) return 1;

  std::printf("\n-- OTA 灰度演示 --\n");
  OtaClient ota("v1.0.0");
  std::printf("activate v1.1.0 -> %s (active=%s)\n",
              ota_state_name(ota.apply({"v1.1.0", 0xA1, 0xA1, true, true, true})),
              ota.current().c_str());
  std::printf("activate v1.2.0 failed -> %s (active=%s)\n",
              ota_state_name(ota.apply({"v1.2.0", 0xB2, 0xB2, true, true, false})),
              ota.current().c_str());
  std::printf("activate v1.3.0 bad crc -> %s (active=%s)\n",
              ota_state_name(ota.apply({"v1.3.0", 0xC3, 0xC4, true, true, true})),
              ota.current().c_str());
  if (ota.current() != "v1.1.0" || ota.previous() != "v1.0.0") return 1;

  std::printf("\n-- 遥测批缓存/断网续传演示 --\n");
  TelemetryQueue tq(4, 1);
  std::printf("offline enqueue seq=%llu,%llu\n",
              static_cast<unsigned long long>(tq.enqueue(ClockQuality::kSynced, {{1, 32.4}})),
              static_cast<unsigned long long>(tq.enqueue(ClockQuality::kSynced, {{1, 32.5}})));
  std::printf("flush offline sent=%zu pending=%zu\n", tq.flush(false).first, tq.pending());
  const auto up = tq.flush(true);
  std::printf("flush online sent=%zu last_seq=%llu\n", up.first,
              static_cast<unsigned long long>(up.second));
  if (up.first != 2 || up.second != 2) return 1;

  std::printf("alerts=%d\n", alerts);
  std::printf("ph22-project demo OK\n");
  return 0;
}

} // namespace

int main(int argc, char **argv) {
  const std::string cmd = argc > 1 ? argv[1] : "demo";
  if (cmd == "test") return run_tests();
  if (cmd == "demo") return run_demo();
  std::printf("usage: %s [test|demo]\n", argv[0]);
  return 2;
}
