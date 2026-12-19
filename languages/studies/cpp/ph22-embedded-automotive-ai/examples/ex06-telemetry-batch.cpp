// ex06-telemetry-batch.cpp —— 车云遥测批缓存与断网续传（ph22 示例 6，已实测）
// 编译运行：
//   clang++ -std=c++20 -Wall -Wextra ex06-telemetry-batch.cpp -o /tmp/ph22-ex06 && /tmp/ph22-ex06
//
// 教学点：
//   ① 遥测协议最小字段：batch_id、device_seq、clock_quality、records；
//      与 engineering/vehicle-telematics-platform/q11-q12/telemetry_v1.proto 的 UplinkBatch 语义对齐；
//   ② device_seq 单调递增用于缺口检测：入队 +1，持久化跨重启（本示例模拟进程内）；
//   ③ 断网时缓存待发批次（固定容量环形队列），恢复后按序补传并报告 dropped/queued；
//   ④ 时钟不同步时样本标记 quality/不伪造时间，重连后不丢序号。

#include <array>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <string>
#include <utility>
#include <vector>

namespace {

enum class ClockQuality { kSynced, kEstimated, kUnsynced };

struct SignalSample {
  std::uint32_t signal_id;
  double value;
};

struct UplinkBatch {
  std::string batch_id;
  std::uint64_t device_seq;
  ClockQuality clock;
  std::vector<SignalSample> samples;
};

const char *to_string(ClockQuality q) {
  switch (q) {
    case ClockQuality::kSynced: return "SYNCED";
    case ClockQuality::kEstimated: return "ESTIMATED";
    case ClockQuality::kUnsynced: return "UNSYNCED";
  }
  return "UNKNOWN";
}

class TelemetryQueue {
public:
  TelemetryQueue(std::size_t max_pending, std::uint64_t start_seq)
      : max_pending_(max_pending), next_seq_(start_seq) {}

  // 采集一批：生成 device_seq 并入队；队列满时丢弃最旧批次并计数
  std::uint64_t enqueue(ClockQuality q, std::vector<SignalSample> samples) {
    const std::uint64_t seq = next_seq_++;
    pending_.push_back({"batch-" + std::to_string(seq), seq, q, std::move(samples)});
    while (pending_.size() > max_pending_) {
      pending_.pop_front();
      ++dropped_;
    }
    return seq;
  }

  // 恢复连接后按 seq 升序发送；返回发送的批次数与最后发送的 seq
  std::pair<std::size_t, std::uint64_t> flush(bool online) {
    if (!online) return {0, 0};
    std::size_t sent = 0;
    std::uint64_t last = 0;
    while (!pending_.empty()) {
      auto &batch = pending_.front();
      std::printf("  send %s device_seq=%llu clock=%s samples=%zu\n",
                  batch.batch_id.c_str(),
                  static_cast<unsigned long long>(batch.device_seq),
                  to_string(batch.clock), batch.samples.size());
      last = batch.device_seq;
      pending_.pop_front();
      ++sent;
    }
    return {sent, last};
  }

  std::size_t pending() const { return pending_.size(); }
  std::uint64_t dropped() const { return dropped_; }
  std::uint64_t next_seq() const { return next_seq_; }

private:
  std::size_t max_pending_;
  std::uint64_t next_seq_;
  std::uint64_t dropped_{0};
  std::deque<UplinkBatch> pending_;
};

} // namespace

int main() {
  TelemetryQueue q(/*max_pending=*/4, /*start_seq=*/1);
  std::printf("offline: enqueue 3 batches\n");
  const auto s1 = q.enqueue(ClockQuality::kSynced, {{1, 32.4}, {2, 1500.0}});
  const auto s2 = q.enqueue(ClockQuality::kSynced, {{1, 32.5}, {2, 1505.0}});
  const auto s3 = q.enqueue(ClockQuality::kUnsynced, {{1, 33.0}});
  std::printf("seqs=%llu,%llu,%llu pending=%zu\n",
              static_cast<unsigned long long>(s1), static_cast<unsigned long long>(s2),
              static_cast<unsigned long long>(s3), q.pending());

  std::printf("offline: flush should send nothing\n");
  auto offline = q.flush(false);
  if (offline.first != 0 || q.pending() != 3) return 1;

  std::printf("online: flush all in order\n");
  auto online = q.flush(true);
  if (online.first != 3 || online.second != s3 || q.pending() != 0) return 1;
  if (q.next_seq() != s3 + 1) return 1;

  std::printf("overflow: enqueue 6 batches with max_pending=4\n");
  for (int i = 0; i < 6; ++i) {
    q.enqueue(ClockQuality::kSynced, {{1, static_cast<double>(i)}});
  }
  std::printf("pending=%zu dropped=%llu next_seq=%llu\n", q.pending(),
              static_cast<unsigned long long>(q.dropped()),
              static_cast<unsigned long long>(q.next_seq()));
  if (q.pending() != 4 || q.dropped() != 2) return 1;
  auto flushed = q.flush(true);
  if (flushed.first != 4) return 1;
  std::printf("ex06 OK\n");
  return 0;
}
