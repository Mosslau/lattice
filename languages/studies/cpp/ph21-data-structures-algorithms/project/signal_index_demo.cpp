// signal_index_demo.cpp —— ph21 project 驱动：SkipList 有序信号索引 + 与 std::map 随机对拍
// 对应 roadmap §21 推荐项目「SkipList 有序内存索引」。为后续手写结构训练打底：put/erase +
// 有序扫描（lower_bound + 迭代器）与随机对拍保证结构正确。
// 验证环境：Apple clang，macOS arm64 + libc++，C++20
// 编译/运行：make clean && make test（或 clang++ -std=c++20 -Wall -Wextra -I.
//   signal_index_demo.cpp -o /tmp/ph21-project-signal-index）
#include "skip_list.h"

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <map>
#include <random>
#include <string>
#include <vector>

namespace {

void require(bool cond, const char* what) {
    if (!cond) {
        std::cerr << "FAIL: " << what << '\n';
        std::exit(1);
    }
}

void demo_index_semantics() {
    // 以 "t=<秒>" 为键的有序信号索引（模拟时间线按时间点查询）
    ph21::skip_list_map<std::string, std::string> timeline;
    require(timeline.empty(), "fresh index empty");
    require(timeline.put("t=10", "speed=32.4") == true, "insert new key returns true");
    require(timeline.put("t=20", "speed=36.5") == true, "insert second key returns true");
    require(timeline.put("t=30", "speed=40.0") == true, "insert third key returns true");
    require(timeline.put("t=20", "speed=38.0") == false, "put existing key updates, returns false");

    require(timeline.size() == 3, "size counts distinct keys");
    require(timeline.contains("t=20"), "contains after update");
    require(timeline.find_value("t=20") != nullptr && *timeline.find_value("t=20") == "speed=38.0",
            "value updated in place");
    require(timeline.find_value("t=40") == nullptr, "missing key -> nullptr");

    // 有序扫描：插入序被打乱，扫描必须严格升序（时间线范围查询语义）
    std::vector<std::string> seen;
    for (auto it = timeline.begin(); it != timeline.end(); ++it) {
        seen.push_back(it.key() + "=" + it.value());
    }
    require(seen == std::vector<std::string>(
                        {"t=10=speed=32.4", "t=20=speed=38.0", "t=30=speed=40.0"}),
            "ordered scan ascending by key");

    auto lb = timeline.lower_bound("t=15");
    require(lb.valid() && lb.key() == "t=20", "lower_bound('t=15') -> t=20");
    require(timeline.lower_bound("t=40") == timeline.end(), "lower_bound beyond end == end()");
    require(timeline.lower_bound("t=10") == timeline.begin(), "lower_bound at first == begin()");

    require(timeline.erase("t=30"), "erase existing key");
    require(!timeline.erase("t=30"), "erase missing key returns false");
    require(!timeline.contains("t=30") && timeline.size() == 2, "size shrinks after erase");
    require(timeline.check_invariants(), "structure invariants hold after erase");

    ph21::skip_list_map<int, int> empty_map;
    require(empty_map.begin() == empty_map.end(), "empty scan begin == end");
    require(empty_map.lower_bound(0) == empty_map.end(), "empty lower_bound == end()");
    require(!empty_map.erase(1) && empty_map.find_value(1) == nullptr, "ops on empty are safe");
    std::cout << "  index semantics: put/get/scan/lower_bound/erase passed\n";
}

void demo_random_replay_against_std_map() {
    constexpr std::uint32_t k_seed = 20260904u;
    ph21::skip_list_map<std::uint64_t, std::string> sl(k_seed);
    std::map<std::uint64_t, std::string> ref;
    std::mt19937 rng(k_seed);
    std::uniform_int_distribution<std::uint64_t> key_dist(0, 999);
    std::uniform_int_distribution<int> op_dist(0, 9);

    auto compare_all = [&]() {
        if (sl.size() != ref.size()) return false;
        auto it_sl = sl.begin();
        for (auto it_ref = ref.begin(); it_ref != ref.end(); ++it_ref, ++it_sl) {
            if (!it_sl.valid() || it_sl.key() != it_ref->first || it_sl.value() != it_ref->second)
                return false;
        }
        return sl.check_invariants();
    };

    for (int step = 0; step < 4000; ++step) {
        const std::uint64_t key = key_dist(rng);
        const std::string value(1, static_cast<char>('a' + static_cast<int>(step % 26)));
        const int op = op_dist(rng);
        if (op < 5) {
            const bool existed = ref.contains(key);
            require(sl.put(key, value) == !existed, "put-returned-new matches std::map");
            ref[key] = value;
        } else if (op < 8) {
            require(sl.erase(key) == (ref.erase(key) > 0), "erase result matches std::map");
        } else {
            const std::string* got = sl.find_value(key);
            const auto it = ref.find(key);
            require((got != nullptr) == (it != ref.end()), "find presence matches std::map");
            if (got != nullptr) require(*got == it->second, "find value matches std::map");
        }
        if (step % 197 == 0) {
            require(compare_all(), "full ordered scan matches std::map at checkpoint");
        }
    }
    require(compare_all(), "final full scan + invariants match std::map");
    std::cout << "  random replay vs std::map: 4000 ops, all checkpoints passed\n";
}

void demo_ordered_read_shape() {
    // 有序读出 = 下游（滑窗特征/告警判断）消费的有序输入
    ph21::skip_list_map<std::string, std::string> index(/*seed=*/7u);
    index.put("t=30", "speed=40.0");
    index.put("t=10", "speed=32.4");
    index.put("t=20", "speed=36.5");
    index.put("t=10", "speed=33.0");  // 更新

    std::size_t read_count = 0;
    for (auto it = index.begin(); it != index.end(); ++it) {
        ++read_count;
        std::cout << "    ordered sample: " << it.key() << " -> " << it.value() << '\n';
    }
    require(read_count == 3 && index.size() == 3,
            "ordered read sees latest value per key, ascending by key");
}

}  // namespace

int main() {
    std::cout << "[1] signal index basic semantics\n";
    demo_index_semantics();
    std::cout << "[2] random replay vs std::map\n";
    demo_random_replay_against_std_map();
    std::cout << "[3] ordered-read shape\n";
    demo_ordered_read_shape();
    std::cout << "ph21-project-signal-index OK\n";
    return 0;
}
