// sol-04-ota-rollback.cpp —— 练习 4 参考实现：OTA 状态机与回滚（已实测）
// clang++ -std=c++20 -Wall -Wextra sol-04-ota-rollback.cpp -o /tmp/ph22-sol04 && /tmp/ph22-sol04
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <string>
#include <utility>
#include <vector>

namespace {

enum class State { Idle, Verified, Compatible, Active, Rejected, RolledBack };

struct Package {
  std::string version;
  bool crc_ok = false;
  bool sign_ok = false;
  bool compatible = false;
  bool activate_ok = false;
};

class Client {
public:
  explicit Client(std::string v) : current_(std::move(v)) {}

  State install(const Package &p) {
    state_ = State::Idle;
    if (!p.crc_ok) return reject();
    if (!p.sign_ok) return reject();
    state_ = State::Verified;
    if (!p.compatible) return reject();
    state_ = State::Compatible;
    if (!p.activate_ok) {
      state_ = State::RolledBack;
      ledger_.push_back({p.version, current_, state_});
      return state_;
    }
    previous_ = current_;
    current_ = p.version;
    state_ = State::Active;
    ledger_.push_back({p.version, current_, state_});
    return state_;
  }

  State rollback() {
    if (previous_.empty()) {
      state_ = State::Rejected;
      return state_;
    }
    std::swap(current_, previous_);
    state_ = State::RolledBack;
    ledger_.push_back({"rollback", current_, state_});
    return state_;
  }

  const std::string &current() const { return current_; }
  const std::string &previous() const { return previous_; }
  std::size_t ledger_size() const { return ledger_.size(); }

private:
  State reject() {
    state_ = State::Rejected;
    return state_;
  }
  struct Entry {
    std::string pkg;
    std::string active;
    State state;
  };
  std::string current_;
  std::string previous_{""};
  State state_ = State::Idle;
  std::vector<Entry> ledger_;
};

} // namespace

int main() {
  Client c("v1.0.0");
  assert(c.current() == "v1.0.0" && c.previous().empty());

  const Package good{"v1.1.0", true, true, true, true};
  assert(c.install(good) == State::Active);
  assert(c.current() == "v1.1.0" && c.previous() == "v1.0.0");

  const Package fail_activate{"v1.2.0", true, true, true, false};
  assert(c.install(fail_activate) == State::RolledBack);
  assert(c.current() == "v1.1.0");

  const Package bad_crc{"v1.3.0", false, true, true, true};
  assert(c.install(bad_crc) == State::Rejected);
  assert(c.current() == "v1.1.0");

  const Package bad_sign{"v1.4.0", true, false, true, true};
  assert(c.install(bad_sign) == State::Rejected);

  const Package bad_compat{"v1.5.0", true, true, false, true};
  assert(c.install(bad_compat) == State::Rejected);

  assert(c.rollback() == State::RolledBack);
  assert(c.current() == "v1.0.0");
  assert(c.ledger_size() == 3);

  std::printf("current=%s previous=%s ledger=%zu\n", c.current().c_str(),
              c.previous().c_str(), c.ledger_size());
  std::printf("sol-04 OK\n");
  return 0;
}
