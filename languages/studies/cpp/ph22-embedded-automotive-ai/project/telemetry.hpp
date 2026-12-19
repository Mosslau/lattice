// telemetry.hpp —— 车云遥测批缓存与断网续传（ph22 project）
#pragma once

#include <cstddef>
#include <cstdint>
#include <deque>
#include <string>
#include <utility>
#include <vector>

namespace ph22 {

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

class TelemetryQueue {
public:
  TelemetryQueue(std::size_t max_pending, std::uint64_t start_seq)
      : max_pending_(max_pending), next_seq_(start_seq) {}

  std::uint64_t enqueue(ClockQuality q, std::vector<SignalSample> samples) {
    const std::uint64_t seq = next_seq_++;
    pending_.push_back({"batch-" + std::to_string(seq), seq, q, std::move(samples)});
    while (pending_.size() > max_pending_) {
      pending_.pop_front();
      ++dropped_;
    }
    return seq;
  }

  std::pair<std::size_t, std::uint64_t> flush(bool online) {
    if (!online) return {0, 0};
    std::size_t sent = 0;
    std::uint64_t last = 0;
    while (!pending_.empty()) {
      auto &b = pending_.front();
      last = b.device_seq;
      pending_.pop_front();
      ++sent;
      sent_seqs_.push_back(last);
    }
    return {sent, last};
  }

  std::size_t pending() const { return pending_.size(); }
  std::uint64_t dropped() const { return dropped_; }
  std::uint64_t next_seq() const { return next_seq_; }
  const std::vector<std::uint64_t> &sent_seqs() const { return sent_seqs_; }

private:
  std::size_t max_pending_;
  std::uint64_t next_seq_;
  std::uint64_t dropped_{0};
  std::deque<UplinkBatch> pending_;
  std::vector<std::uint64_t> sent_seqs_;
};

} // namespace ph22
