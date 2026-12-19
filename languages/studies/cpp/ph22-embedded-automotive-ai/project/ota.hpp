// ota.hpp —— OTA 客户端状态机与版本账本（ph22 project）
#pragma once

#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace ph22 {

enum class OtaState { kIdle, kVerified, kCompatible, kActivated, kRejected, kRolledBack };

struct Package {
  std::string version;
  std::uint32_t payload_crc = 0;
  std::uint32_t expected_crc = 0;
  bool signature_ok = false;
  bool compatible = false;
  bool activate_ok = false;
};

struct LedgerEntry {
  std::string package_version;
  std::string active_version;
  OtaState result;
};

class OtaClient {
public:
  explicit OtaClient(std::string initial)
      : current_{std::move(initial)}, previous_{"none"} {}

  OtaState apply(const Package &pkg) {
    state_ = OtaState::kIdle;
    if (pkg.payload_crc != pkg.expected_crc) return reject(pkg);
    if (!pkg.signature_ok) return reject(pkg);
    state_ = OtaState::kVerified;
    if (!pkg.compatible) return reject(pkg);
    state_ = OtaState::kCompatible;
    if (!pkg.activate_ok) {
      state_ = OtaState::kRolledBack;
      ledger_.push_back({pkg.version, current_, state_});
      return state_;
    }
    previous_ = current_;
    current_ = pkg.version;
    state_ = OtaState::kActivated;
    ledger_.push_back({pkg.version, current_, state_});
    return state_;
  }

  OtaState rollback() {
    if (previous_ == "none") {
      state_ = OtaState::kRejected;
      return state_;
    }
    std::swap(current_, previous_);
    state_ = OtaState::kRolledBack;
    ledger_.push_back({"rollback", current_, state_});
    return state_;
  }

  const std::string &current() const { return current_; }
  const std::string &previous() const { return previous_; }
  const std::vector<LedgerEntry> &ledger() const { return ledger_; }

private:
  OtaState reject(const Package &pkg) {
    state_ = OtaState::kRejected;
    ledger_.push_back({pkg.version, current_, state_});
    return state_;
  }

  std::string current_;
  std::string previous_;
  OtaState state_ = OtaState::kIdle;
  std::vector<LedgerEntry> ledger_;
};

inline const char *ota_state_name(OtaState s) {
  switch (s) {
    case OtaState::kIdle: return "IDLE";
    case OtaState::kVerified: return "VERIFIED";
    case OtaState::kCompatible: return "COMPATIBLE";
    case OtaState::kActivated: return "ACTIVATED";
    case OtaState::kRejected: return "REJECTED";
    case OtaState::kRolledBack: return "ROLLED_BACK";
  }
  return "UNKNOWN";
}

} // namespace ph22
