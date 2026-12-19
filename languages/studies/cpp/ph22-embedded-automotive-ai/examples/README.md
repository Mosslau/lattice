# examples —— C++ 嵌入式、车载与端侧 AI 工程阶段完整示例

本目录是主文档第 6 章示例 1~6 的完整可运行版，覆盖 roadmap ph22「学习内容」的六块：寄存器/静态分配（ex01）、无锁 SPSC 环形缓冲 + 滑窗（ex02）、CAN/DBC 编解码（ex03）、OTA 客户端状态机与回滚（ex04）、INT8 端侧推理与延迟测量（ex05）、车云遥测批缓存与断网续传（ex06）。

验证环境（本机实测）：**Apple clang 17.0.0**（`clang++`，macOS arm64，libc++）。全部代码 `clang++ -std=c++20 -Wall -Wextra` 编译零警告、退出码 0；产物写 `/tmp/ph22-ex/`，仓库零残留。

## 一键构建与运行

```bash
make all      # 构建并运行全部示例
make ex01-embedded-registers   # 只构建某个（ex01 ~ ex06）
make clean    # 清理 /tmp/ph22-ex
```

## 示例清单

| 组 | 文件 | 覆盖主题 | 实测要点 |
|----|------|---------|----------|
| ex01 | `ex01-embedded-registers.cpp` | `std::array<volatile uint32_t,4>`、`constexpr` 字段表、`static_assert`、RAII `ScopedEnable` 恢复现场 | CTRL 配置后 `0x0000400c`（div=3 thresh=64）；进入作用域使能 `0x0000400d`；离开恢复 `0x0000400c` |
| ex02 | `ex02-spsc-ring.cpp` | `std::atomic` acquire/release SPSC 队列、缓存行对齐、滑窗均值/最值 | 容量 8 压入 12 个后 4 个 FULL；窗口 4 在 t=4 输出 mean=13.000 min=11.0 max=15.0 |
| ex03 | `ex03-can-dbc-codec.cpp` | `std::span<const uint8_t,8>` 帧视图、Motorola/Intel 位序双向编解码、按 (bus,id) 查表、`std::optional` 无效返回 | SP1 帧 `0E 42 00 00 00 00 00 00` → 36.50 km/h，错总线 0；四轮轮速 `0C A8 0C B2 0C 76 0C 94` 往返 32.40/32.50/31.90/32.20；300 km/h 被拒 |
| ex04 | `ex04-ota-client.cpp` | OTA 状态机：校验和→验签→兼容性→激活→失败回滚、版本账本 | 5 个场景：v1.1.0 激活成功；v1.2.0 激活失败回滚到 v1.1.0；v1.3.0 CRC 拒绝；v1.4.0 不兼容拒绝；手动回滚到 v1.0.0 |
| ex05 | `ex05-int8-inference.cpp` | 固定维度 `std::array` 推理封装、对称 INT8 量化、int32 累加、FP32 对比、`steady_clock` 延迟 | 4 输出 max_abs_err=0.00886；20000 次推理均摊 0.247 µs/infer（本机数值，随机器变化） |
| ex06 | `ex06-telemetry-batch.cpp` | UplinkBatch 语义（batch_id / device_seq / clock / samples）、断网缓存、按序补传、队列满丢弃计数 | 离线入队 seq=1,2,3；离线 flush 发 0；在线按序发送 3 批；容量 4 入队 6 批后 `pending=4 dropped=2` |

## 逐文件命令（可复现）

```bash
mkdir -p /tmp/ph22-ex
clang++ -std=c++20 -Wall -Wextra ex01-embedded-registers.cpp -o /tmp/ph22-ex/ex01 && /tmp/ph22-ex/ex01
clang++ -std=c++20 -Wall -Wextra ex02-spsc-ring.cpp -o /tmp/ph22-ex/ex02 && /tmp/ph22-ex/ex02
clang++ -std=c++20 -Wall -Wextra ex03-can-dbc-codec.cpp -o /tmp/ph22-ex/ex03 && /tmp/ph22-ex/ex03
clang++ -std=c++20 -Wall -Wextra ex04-ota-client.cpp -o /tmp/ph22-ex/ex04 && /tmp/ph22-ex/ex04
clang++ -std=c++20 -Wall -Wextra ex05-int8-inference.cpp -o /tmp/ph22-ex/ex05 && /tmp/ph22-ex/ex05
clang++ -std=c++20 -Wall -Wextra ex06-telemetry-batch.cpp -o /tmp/ph22-ex/ex06 && /tmp/ph22-ex/ex06
```

## 关键提醒

- **SPSC 的内存序**：生产者写完数据后以 `release` 发布 `head`，消费者以 `acquire` 读 `head` 后再读数据；tail 同理。用 `relaxed` 读写索引会偶发读到未写完的数据（本示例单线程不能暴露，但写法必须按 acquire/release 纪律）。
- **`std::span` 不拥有数据**：帧视图指向调用方栈缓冲，不能在缓冲销毁后返回 `span`（这是 ph12 生命周期知识的应用）。
- **OTA 先校验后激活**：CRC/签名/兼容性任一失败都不应碰当前运行版本；激活失败必须能退回 `previous`（ex04 的 `current_/previous_` 双包指针）。
- **遥测断网续传靠序号**：`device_seq` 入队递增，重连后按序补发；队列满丢弃要记账（`dropped`），否则云端无法发现缺口。
