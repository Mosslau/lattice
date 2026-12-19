// ex04-ota-client.cpp —— OTA 客户端状态机与回滚（ph22 示例 4，已实测）
// 编译运行：
//   clang++ -std=c++20 -Wall -Wextra ex04-ota-client.cpp -o /tmp/ph22-ex04 && /tmp/ph22-ex04
//
// 教学点：
//   ① OTA 流程：下载 → 校验和 → 验签 → 兼容性检查 → 激活 → 成功/回滚；
//   ② 本机始终保留当前包与上一可用包两份版本；激活失败自动回退到上一版本；
//   ③ 版本账本记录每次尝试的结果（目标版本、实际版本、状态），可追溯；
//   ④ 用 enum class + 显式状态转换表达流程，避免布尔标志散落各处。

#include <array>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

enum class OtaState {
  kIdle,
  kDownloaded,
  kVerified,
  kCompatible,
  kActivated,
  kRejected,
  kRolledBack,
};

const char *to_string(OtaState s) {
  switch (s) {
    case OtaState::kIdle: return "IDLE";
    case OtaState::kDownloaded: return "DOWNLOADED";
    case OtaState::kVerified: return "VERIFIED";
    case OtaState::kCompatible: return "COMPATIBLE";
    case OtaState::kActivated: return "ACTIVATED";
    case OtaState::kRejected: return "REJECTED";
    case OtaState::kRolledBack: return "ROLLED_BACK";
  }
  return "UNKNOWN";
}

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
  OtaClient(std::string initial_version, std::uint32_t initial_crc)
      : current_{"v0.0.0", 0}, previous_{std::move(initial_version), initial_crc} {
    // 出厂版本放在 previous，等待第一次升级；当前运行版本是 initial_version
    current_ = previous_;
    previous_ = {"none", 0};
  }

  const Package &current() const { return current_; }
  const Package &previous() const { return previous_; }
  const std::vector<LedgerEntry> &ledger() const { return ledger_; }
  OtaState state() const { return state_; }

  OtaState apply(const Package &pkg, bool trace) {
    state_ = OtaState::kDownloaded;
    if (trace) std::printf("  [ota] download %s (crc=0x%08x)\n", pkg.version.c_str(), pkg.payload_crc);
    // 1) 校验和
    if (pkg.payload_crc != pkg.expected_crc) return reject(pkg, trace, "crc mismatch");
    state_ = OtaState::kVerified;
    // 2) 验签
    if (!pkg.signature_ok) return reject(pkg, trace, "bad signature");
    // 3) 兼容性
    if (!pkg.compatible) return reject(pkg, trace, "incompatible hardware/firmware");
    state_ = OtaState::kCompatible;
    // 4) 激活：失败回滚到上一可用版本
    if (!pkg.activate_ok) {
      state_ = OtaState::kRolledBack;
      ledger_.push_back({pkg.version, current_.version, state_});
      if (trace) std::printf("  [ota] activate failed, rollback -> %s\n", current_.version.c_str());
      return state_;
    }
    previous_ = current_;
    current_ = pkg;
    state_ = OtaState::kActivated;
    ledger_.push_back({pkg.version, current_.version, state_});
    if (trace) std::printf("  [ota] activated %s (previous=%s)\n", current_.version.c_str(), previous_.version.c_str());
    return state_;
  }

  OtaState rollback(bool trace) {
    if (previous_.version == "none") {
      state_ = OtaState::kRejected;
      return state_;
    }
    std::swap(current_, previous_);
    state_ = OtaState::kRolledBack;
    ledger_.push_back({"rollback", current_.version, state_});
    if (trace) std::printf("  [ota] manual rollback -> %s\n", current_.version.c_str());
    return state_;
  }

private:
  OtaState reject(const Package &pkg, bool trace, const char *why) {
    state_ = OtaState::kRejected;
    ledger_.push_back({pkg.version, current_.version, state_});
    if (trace) std::printf("  [ota] reject %s: %s\n", pkg.version.c_str(), why);
    return state_;
  }

  Package current_{"", 0};
  Package previous_{"", 0};
  OtaState state_{OtaState::kIdle};
  std::vector<LedgerEntry> ledger_;
};

} // namespace

int main() {
  OtaClient client("v1.0.0", 0x11111111u);
  std::printf("initial active=%s\n", client.current().version.c_str());

  std::printf("\n[case 1] good package v1.1.0\n");
  const Package good{"v1.1.0", 0xAAAA0001u, 0xAAAA0001u, true, true, true};
  if (client.apply(good, true) != OtaState::kActivated) return 1;
  if (client.current().version != "v1.1.0" || client.previous().version != "v1.0.0") return 1;

  std::printf("\n[case 2] activation failure v1.2.0 -> rollback\n");
  const Package bad_activate{"v1.2.0", 0xBBBB0002u, 0xBBBB0002u, true, true, false};
  if (client.apply(bad_activate, true) != OtaState::kRolledBack) return 1;
  if (client.current().version != "v1.1.0") return 1;

  std::printf("\n[case 3] crc mismatch v1.3.0 -> rejected\n");
  const Package bad_crc{"v1.3.0", 0xCCCC0003u, 0xCCCC0004u, true, true, true};
  if (client.apply(bad_crc, true) != OtaState::kRejected) return 1;
  if (client.current().version != "v1.1.0") return 1;

  std::printf("\n[case 4] incompatible v1.4.0 -> rejected\n");
  const Package incompatible{"v1.4.0", 0xDDDD0004u, 0xDDDD0004u, true, false, true};
  if (client.apply(incompatible, true) != OtaState::kRejected) return 1;

  std::printf("\n[case 5] manual rollback -> %s\n", client.rollback(true) == OtaState::kRolledBack ? "OK" : "FAIL");
  if (client.current().version != "v1.0.0") return 1;

  std::printf("\nledger entries=%zu\n", client.ledger().size());
  for (const auto &e : client.ledger()) {
    std::printf("  pkg=%-8s active=%-8s result=%s\n", e.package_version.c_str(),
                e.active_version.c_str(), to_string(e.result));
  }
  std::printf("ex04 OK\n");
  return 0;
}
