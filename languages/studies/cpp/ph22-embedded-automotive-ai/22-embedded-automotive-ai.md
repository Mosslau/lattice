# C++ 嵌入式、车载与端侧 AI 工程阶段

> 面向嵌入式、车载与端侧 AI 场景：用 C++20 的 RAII、固定容量容器、`std::span`、`std::atomic` 与 constexpr 组织资源受限的车端程序——寄存器与静态分配、无锁 SPSC 队列、CAN/DBC 编解码、OTA 客户端状态机与回滚、INT8 端侧推理、车云遥测批缓存与断网续传。

## 1. 概述

本阶段是学习路线的第 22 步（roadmap §22 目标：**面向嵌入式、车载与端侧 AI 场景，用 C++ 的资源受限与零成本抽象能力组织车端程序，完成 CAN/DBC 编解码、OTA 状态机与回滚、INT8 端侧推理、遥测批缓存与断网续传**）。ph21 把数据结构和复杂度基础备好；本阶段把这些能力放进真实车端约束：**固定内存、确定性延迟、外设寄存器、协议帧、固件版本与断网环境**。ph23 接着进入向量检索与 AI 推理引擎方向。

| 核心维度 | 覆盖内容 |
|----------|---------|
| 嵌入式 C++ 约束 | 固定容量容器、`std::array`/`std::span`、无堆/静态分配、`constexpr` 配置表、`volatile` 寄存器块、RAII 恢复现场、`-fno-exceptions`/`-fno-rtti` 可选策略 |
| 寄存器与位操作 | `std::array<volatile uint32_t, N>`、`Field{shift,width}`、`static_assert` 布局断言（ex01） |
| 实时并发 | `std::atomic` acquire/release 的无锁 SPSC 环形队列、缓存行对齐、滑窗均值/标准差（ex02） |
| 车载 CAN/DBC | `std::span<const uint8_t,8>` 帧视图、Motorola 大端锯齿位号与 Intel 小端、factor/offset、按 `(bus,id)` 查表、`std::optional` 无效返回（ex03） |
| OTA 客户端 | 下载→校验和→验签→兼容性→激活→失败回滚；当前/上一可用双版本与版本账本（ex04） |
| 端侧 AI | 固定维度推理封装、对称 INT8 量化、int32 累加、FP32 误差对比、`steady_clock` 延迟测量（ex05） |
| 车云链路 | `UplinkBatch` 字段语义（`batch_id`/`device_seq`/`clock_quality`/`samples`）、断网缓存、按序补传、队列满丢弃计数（ex06） |
| 交叉编译与部署 | ARM Linux / CMake toolchain、资源预算（内存/栈/延迟）、无异常模式约束（概念） |

**边界声明**：本阶段只涉及**单机、CPU、纯标准库可验证的车端 C++ 工程**，**不涉及 RTOS 内核与驱动开发（属嵌入式方向）、不涉及真实 CAN 控制器/ISO-TP 底层驱动与 AUTOSAR 协议栈（本阶段用帧编解码与状态机表达协议语义）、不涉及真实签名算法（OTA 验签用 `signature_ok` 标志模拟；真实工程用 ECDSA/Ed25519 + 硬件密钥）、不涉及真实 ONNX Runtime/TFLite 集成（ex05 用固定维度线性层演示量化与延迟的接口形态，真实库只用同一套 wrapper 结构）、不涉及真实 MQTT/protobuf 网络栈（ex06 用内存队列与结构体表达 `UplinkBatch` 的语义，序列化与传输在 Q11–Q12 落地）**。与 ph09/ph19 的分工：ph09 讲文件/网络 IO，ph19 讲 ABI/动态库/plugin；本阶段讲的是这些能力在**车端资源受限与实时约束**下的组织方式。与 ph23 的分工：本阶段是**端侧/嵌入式与车载**，ph23 是**向量检索与 AI 推理引擎**。

## 2. 来源与演变

车端软件的演进路径很清晰：**从裸机 C 到资源受限 C++，再到「车端运行平台」**。1990 年代 Bosch 的 CAN 2.0（1991）与汽车电子 ECU 普及让 C 成为固件主流；2000 年代 C++ 在嵌入式领域逐步解禁（Qt Embedded、Lua、嵌入式 Linux），**RAII 与模板在「零成本抽象」承诺下适合中断/实时组件的资源管理**；2010 年代 AUTOSAR Adaptive 与车规 Linux、ARM Cortex-A/R、**OTA**（2015 年后特斯拉 FSD/整车 OTA 带动）把「可升级的软件平台」变成车端标配；2017 年后 **端侧推理**（ONNX Runtime、TensorFlow Lite、TensorRT）与 **INT8 量化**进入车机/域控；2020 年代**车云协同与 OTA 灰度/回滚**成为智能汽车软件工程的核心闭环（对应 Lattice Q11/Q12 的车端运行平台与 TSP 模型发布）。工程上同时期形成的两个纪律——**固定容量与确定性延迟**、**版本账本与回滚**——正是本阶段的主线。

| 版本/里程碑 | 年份 | 主要变化 |
|------|------|---------|
| CAN 2.0 / DBC | 1991 / 1990s | 广播总线与信号字典；`(bus,id)` 帧 + factor/offset |
| C++98 / C++11 | 1998 / 2011 | RAII、STL、`std::atomic`、`std::array` 成熟；嵌入式 C++ 可用性提升 |
| 汽车 OTA 普及 | 2015 前后 | 特斯拉整车 OTA 带动「下载→校验→验签→激活→回滚」流程标准化 |
| ONNX / ONNX Runtime | 2017 / 2018 | 跨框架模型表示与端侧推理运行时；C++ API 成为端侧集成主入口 |
| INT8 量化 / TFLite Micro | 2018~2019 | 对称量化 + int32 累加；MCU/端侧低延迟推理 |
| AUTOSAR Adaptive / 车规 Linux | 2017~2020 | 服务化车端平台、OTA 与诊断接口标准化 |
| C++20 | 2020 | 本阶段基线：`std::span`、concepts、`constexpr`、`std::atomic` 等稳定可用 |
| 车云协同与影子/灰度发布 | 2020s | 批次选车、目标/实际版本账本、失败回滚成为标配（Lattice Q11–Q12 的设计对象） |

本文示例以 **C++20** 为基线（与 ph21 同口径：`std::span`/`constexpr`/concepts/`std::atomic` 已稳定），验证工具链 **Apple clang 17.0.0**（`clang++`，macOS arm64 + libc++）。全部代码纯标准库（无第三方依赖）：examples/（6 个）、exercises/（5 题）、project/（`edge_runtime`）均已在本环境 `-std=c++20 -Wall -Wextra` 编译运行验证（零警告、断言全绿）；文中数字均来自实测输出。

## 3. 语法与参数

### 3.1 嵌入式 C++ 的寄存器与静态分配

嵌入式 C++ 的第一原则：**默认不用堆、默认用 `std::array`/`std::span` 表达固定大小与视图，用 `constexpr` 把配置表编译进 rodata**。寄存器块用 `std::array<volatile std::uint32_t, N>`，字段用 `constexpr Field{shift,width}` 描述：

```cpp
struct Field {
  std::uint32_t shift;
  std::uint32_t width;
  constexpr std::uint32_t mask() const { return (1u << width) - 1u; }
  constexpr std::uint32_t get(std::uint32_t r) const { return (r >> shift) & mask(); }
  constexpr std::uint32_t set(std::uint32_t r, std::uint32_t v) const {
    return (r & ~(mask() << shift)) | ((v & mask()) << shift);
  }
};
using RegisterBlock = std::array<volatile std::uint32_t, kRegCount>;
static_assert(sizeof(RegisterBlock) == kRegCount * 4);
```

RAII 很适合「配置寄存器—干活—恢复现场」：`ScopedEnable` 构造时保存旧值并置位，析构时恢复（ex01 实测 `0x0000400c → 0x0000400d → 0x0000400c`，作用域外 THRESH=64 与 DIV=3 未被误改）。`-fno-exceptions -fno-rtti` 是车端常见编译选项，本阶段代码不依赖异常/RTTI（仅在教学 demo 中按需使用标准库容器，真实嵌入式项目会用固定容器替代）。

### 3.2 无锁 SPSC 环形缓冲与内存序

单生产者单消费者队列只需两个原子索引：**生产者写 `head`、消费者写 `tail`**。关键在内存序：

```cpp
bool push(const T &v) {
  const auto head = head_.load(std::memory_order_relaxed);
  const auto tail = tail_.load(std::memory_order_acquire);
  if (head - tail == Cap) return false;
  slots_[head & (Cap - 1)] = v;           // 先写数据
  head_.store(head + 1, std::memory_order_release); // release 发布
  return true;
}
```

- 数据写入必须在 `head` 发布之前完成；`release` 保证之前的写对后续 `acquire` 读者可见。
- 读端 `head_.load(acquire)` 成功后再读槽位；若用 `relaxed`，CPU/编译器可能重排导致读到未写完的值。
- `alignas(64)` 把 head/tail 分到不同缓存行，减少伪共享；容量取 2 的幂用 `& (Cap-1)` 定位。
- 滑窗统计（均值/最值/方差）对当前队列遍历即可；ex02 实测窗口 4 在 t=4 输出 `mean=13.000 min=11.0 max=15.0`，容量 8 压入 12 个值 4 个 FULL。

### 3.3 CAN/DBC 编解码：`std::span` 与 `std::optional`

C++ 用 `std::span<const std::uint8_t, 8>` 表达「固定 8 字节帧视图」——不拥有数据、零拷贝、长度编译期固定；用 `constexpr std::array<Signal, N>` 把 DBC 信号表放进只读段；用 `std::optional<double>` 表达「无效/越界/错总线」：

```cpp
// Motorola 大端锯齿位号：start 为 MSB 位号，字节内 7→0 后跳下一字节 7
std::uint64_t get_be_bits(FrameView f, std::uint32_t start, std::uint32_t len) {
  std::uint64_t raw = 0;
  std::uint32_t p = start;
  for (std::uint32_t i = 0; i < len; ++i) {
    raw = (raw << 1) | ((f[p / 8] >> (p % 8)) & 1u);
    p = (p % 8 == 0u) ? p + 15u : p - 1u;
  }
  return raw;
}
```

实测（ex03）：SP1 帧 `0E 42 00 00 00 00 00 00` 解出 36.50 km/h，错总线返回 false；四轮轮速帧 `0C A8 0C B2 0C 76 0C 94` 往返 32.40/32.50/31.90/32.20 全部一致；同 ID `0x0AA` 在 bus0 为 `VSC1F01`、bus1 为 `BODY_0AA`；300 km/h 编码被拒。**C++ 的收益是类型安全（`std::optional` 强迫调用方处理无效）与零开销视图（`std::span` 不拷贝 8 字节帧）**。

### 3.4 OTA 客户端：枚举状态机与双版本账本

OTA 的核心是**先校验、后激活、失败可回退**，以及**版本账本可追溯**。用 `enum class OtaState` 表达流程，客户端保留 `current_` 与 `previous_` 两份版本：

```cpp
OtaState apply(const Package &pkg) {
  if (pkg.payload_crc != pkg.expected_crc) return reject(pkg);   // 1) 校验和
  if (!pkg.signature_ok) return reject(pkg);                     // 2) 验签
  state_ = OtaState::kVerified;
  if (!pkg.compatible) return reject(pkg);                       // 3) 兼容性
  state_ = OtaState::kCompatible;
  if (!pkg.activate_ok) {                                        // 4) 激活失败→回滚
    state_ = OtaState::kRolledBack;
    ledger_.push_back({pkg.version, current_, state_});
    return state_;
  }
  previous_ = current_;                                          // 5) 激活成功：双版本切换
  current_ = pkg.version;
  state_ = OtaState::kActivated;
  ledger_.push_back({pkg.version, current_, state_});
  return state_;
}
```

实测（ex04）：5 条账本记录——v1.1.0 成功激活（previous=v1.0.0）、v1.2.0 激活失败回滚（active 仍 v1.1.0）、v1.3.0 CRC 拒绝、v1.4.0 不兼容拒绝、手动回滚到 v1.0.0。**关键验收点**：任一失败分支都不能改动 `current_`；`previous_` 只在成功激活时更新；`rollback()` 在无上一版本时被拒（返回 Rejected）。

### 3.5 INT8 端侧推理封装与延迟测量

端侧推理框架（ONNX Runtime / TFLite）的调用形态都是：`加载模型 → 设置输入张量 → Run → 读输出`。教学版用固定维度 `std::array` 线性层复刻同一接口，把量化、累加与延迟测量跑通：

```cpp
struct QuantTensor {
  std::array<std::int8_t, kIn> q{};
  double scale{1.0};
};
// 量化：scale = max_abs/127；反量化：acc * x.scale * w.scale + bias
```

实测（ex05）：4 个输出与 FP32 对比，最大绝对误差 0.00886；20000 次推理均摊 **0.247 µs/infer**（本机 Apple clang 17.0.0，数值随机器与优化级别变化；测量用 `std::chrono::steady_clock`）。工程要点：量化误差要**用同一组测试输入与 FP32 对比**；延迟要**做多次取均摊并防编译器消除**（用 sink 累加输出）；真实模型换成 ONNX Runtime C++ API 时，wrapper 与错误处理结构不变。

### 3.6 车云遥测批缓存与断网续传

遥测协议的最小字段与 `engineering/vehicle-telematics-platform/q11-q12/telemetry_v1.proto` 的 `UplinkBatch` 对齐：`batch_id`、`device_seq`（设备级单调序号，用于缺口检测）、`clock_quality`、`samples`。断网时的正确行为是**缓存待发批次、恢复后按 seq 升序补传、队列满丢弃要记账**：

```cpp
std::uint64_t enqueue(ClockQuality q, std::vector<SignalSample> samples) {
  const std::uint64_t seq = next_seq_++;
  pending_.push_back({"batch-" + std::to_string(seq), seq, q, std::move(samples)});
  while (pending_.size() > max_pending_) { pending_.pop_front(); ++dropped_; }
  return seq;
}
```

实测（ex06）：离线入队 seq=1,2,3，离线 flush 发送 0 批；在线 flush 按序发送 3 批（含 `clock=UNSYNCED` 的第 3 批，说明**时钟不同步时仍保留序号而不伪造时间**）；容量 4 下连续入队 6 批后 `pending=4 dropped=2`，发送 seq 从 6 到 9 连续。

### 3.7 交叉编译与资源预算（概念）

```bash
# 车端 ARM Linux 交叉编译示意（本环境未执行）
aarch64-linux-gnu-g++ -std=c++20 -O2 -Wall -Wextra -fno-exceptions -fno-rtti \
  -static-libstdc++ main.cpp -o edge_runtime
```

- **无堆纪律**：核心数据路径用 `std::array`、固定容量 `SpscRing<T,Cap>`、`std::span`；`std::vector` 只用于非实时日志/测试路径。
- **异常/RTTI 开关**：`-fno-exceptions -fno-rtti` 下 `std::optional`、`std::array`、`std::atomic` 全可用；需避免抛异常的容器操作（或使用 `std::nothrow`/固定容器）。
- **内存与延迟预算**：环形缓冲容量 × 元素大小、窗口大小、模型权重（INT8 小于 FP32 4 倍）都要在代码里显式给出常量；延迟用 `steady_clock` 实测并记录环境。
- **结构对齐**：缓存行对齐（`alignas(64)`）、帧缓冲按 `std::array<std::uint8_t,8>` 固定大小，避免热路径分配与拷贝。

## 4. 底层原理

### 4.1 零成本抽象与 RAII 在嵌入式中的边界

C++ 的「零成本抽象」在嵌入式成立的前提是：**不触发动态分配、不依赖异常、不引入隐式的虚表/typeid 开销**。`std::array` 与 C 数组同布局；`std::span` 只是指针 + 长度；`Field::set` 编译后就是几条位运算；`ScopedEnable` 析构在作用域末尾内联。这个边界也解释了为什么车端 C++ 代码常用「固定容器 + 显式错误码/optional」而不是异常——异常表、栈展开（unwind）在实时路径上不可控。RAII 依然可用于资源恢复（锁、寄存器、文件描述符），因为析构在正常路径上就是一条内联操作。

### 4.2 acquire/release 与 SPSC 正确性

内存序要解决两个重排：**编译器重排**和**CPU 重排**。SPSC 的经典错误是把 `head_.store(head+1, relaxed)`——数据写入与索引发布之间无同步关系，消费者可能先看到新索引再读到旧槽位。`release` 存储与 `acquire` 加载构成 synchronizes-with 关系，保证「数据写入 happens-before 索引可见」。反过来读端只有在 `acquire` 之后才安全读取槽位。另一处细节是 `head_.load(relaxed)` 对生产者自己是安全的（只有它写 head），但读取 `tail_` 必须用 `acquire`（消费者 release 过 tail）。`alignas(64)` 防止 head/tail 落同一缓存行带来的伪共享——多核下每次生产/消费都会互相使无效缓存行，吞吐骤降。

### 4.3 位序与协议字段的类型安全

Motorola 锯齿位号与小端 Intel 位号的差别在 C 和 C++ 中完全一致：`start_bit` 的语义随 byte order 变。C++ 的增益来自类型层：`FrameView` 让函数签名明确「只读 8 字节」，`std::optional` 让「无效值」成为类型的一部分（调用方必须解引用前检查），`constexpr Signal` 表在编译期就能检查字段范围。工程上仍然要靠**手工标准答案**（`0x0C1C → 31.00 km/h`）验证位序实现，这是语言特性替代不了的。

### 4.4 OTA 的双版本指针与回滚语义

OTA 的工程本质是**原子切换 + 后向备份**：本机同时保留「当前运行包」与「上一可用包」两份元数据（实际存储中是两个不可写目录 + 一个指针）。激活失败或收到回滚任务时，只需切回上一版本指针并重启服务——**不能让坏包覆盖掉上一可用包**。版本账本记录目标版本与实际版本，对应 TSP 的「下发目标 vs 车端实际运行版本」对账需求（`engineering/vehicle-telematics-platform` 的模型版本管理）。本阶段的 `OtaClient` 用 `current_/previous_` 两个 `std::string` 模拟这一语义。

### 4.5 端侧推理的量化与延迟账本

INT8 量化误差来自 scale 粒度、舍入与饱和；延迟由三部分组成：**量化/输入准备、矩阵乘加（int32 累加）、反量化/后处理**。端侧部署的验收通常是「精度相对 FP32 下降在阈值内 + 延迟/内存满足预算」，对应 Lattice Q10 项目 J 的「量化模型及延迟、内存、精度对比」。测量纪律：固定输入与迭代次数、防止编译器消除结果、报告环境与编译器版本（本机实测 0.247 µs/infer 仅为教学线性层，不是生产 ONNX Runtime 指标）。

### 4.6 断网续传与设备序号

车云链路不可靠是常态：隧道、地库、弱网。正确语义是：**采集批先入持久化队列，序号只增不减；在线时按序补发；队列满时丢弃并计数**。`device_seq` 让云端能检测缺口（收到 1,2,4 知道 3 丢了），`dropped_batches`/`queued_batches` 字段告诉云端当前积压。时钟不同步（`UNSYNCED`）时不能伪造时间戳——`batch_id` 与 `device_seq` 仍可定位批次。

## 5. 使用场景

| 场景 | 用什么 | 对应示例/项目 |
|---|---|---|
| MCU/域控外设配置 | `volatile` 寄存器块、constexpr 字段、RAII 恢复 | ex01、练习 1 |
| 实时信号采集队列 | `std::atomic` SPSC 环、滑窗统计 | ex02、练习 2、project `ring.hpp` |
| 网关 CAN 帧解析 | `std::span` 帧视图、DBC 位序、`(bus,id)` 查表 | ex03、练习 3、project `dbc.hpp` |
| 车端 OTA 客户端 | 校验/签名/兼容性/激活/回滚、版本账本 | ex04、练习 4、project `ota.hpp` |
| 端侧小模型推理 | ONNX Runtime 形态封装、INT8 量化、延迟测量 | ex05、练习 5、project `quant.hpp` |
| 车云遥测上报 | `UplinkBatch` 语义、断网缓存、按序补传 | ex06、project `telemetry.hpp` |
| 车端系统原型串联 | 以上全部 + 行程状态机 | project `edge_runtime` |

**不适合用 C++ 的地方**：离线训练与数据分析（Python）、跨平台 Web 前端、需要快速迭代替换的业务编排。C++ 的位置是**车端运行时、协议栈、推理内核与对延迟/资源敏感的边缘组件**；上层车云平台（TSP、数据中台）按 Lattice 的设计用独立服务实现。

## 6. 代码示例

全部代码见 [`examples/`](./examples/) 与 [`examples/README.md`](./examples/README.md)（命令可复现）。

### 示例 1：寄存器与 RAII（ex01）

`std::array<volatile uint32_t,4>` + `constexpr Field` + `static_assert` + `ScopedEnable` RAII。实测：配置 div=3/thresh=64 后 `ctrl=0x0000400c`；作用域内 `0x0000400d`；作用域外恢复 `0x0000400c`；分频清零不伤阈值。

### 示例 2：SPSC 环与滑窗（ex02）

`std::atomic` acquire/release、`alignas(64)`、容量 8。实测：压入 12 个值 8 成功 4 FULL；`pop` 顺序 0..7；窗口 4 在 t=3 `mean=12.000 min=10.0 max=15.0`，t=4 `mean=13.000`。

### 示例 3：CAN/DBC 编解码（ex03）

`std::span<const uint8_t,8>`、Motorola/Intel 位序、`std::optional`。实测：`SP1 frame: 0E 42 00 00 00 00 00 00 -> 36.50 km/h, wrong_bus_found=0`；四轮轮速帧 `0C A8 0C B2 0C 76 0C 94` 四值正确；`encode 300 km/h accepted=0`。

### 示例 4：OTA 客户端（ex04）

状态机 + 双版本 + 账本。实测 5 条 ledger：`v1.1.0 ACTIVATED`、`v1.2.0 ROLLED_BACK`、`v1.3.0 REJECTED`、`v1.4.0 REJECTED`、`rollback v1.0.0 ROLLED_BACK`。

### 示例 5：INT8 推理与延迟（ex05）

`std::array` 固定层 + 对称量化 + int32 累加 + `steady_clock`。实测 4 输出 max_abs_err=0.00886，20000 次均摊 0.247 µs/infer。

### 示例 6：遥测批缓存（ex06）

`UplinkBatch` 最小结构 + 离线队列 + 在线补传。实测离线 3 批 `pending=3`；在线按序发送 1,2,3；容量 4 入队 6 批后 `pending=4 dropped=2 next_seq=10`。

## 7. 总结

### 关键要点

1. 嵌入式 C++ 默认不分配、不抛异常：用 `std::array`/`std::span`/`constexpr` 固定容量与视图，RAII 管寄存器/资源恢复现场。
2. SPSC 无锁队列靠 `release`/`acquire` 建立 happens-before；索引读写用 `relaxed` 仅在归属单线程的一侧可行；缓存行对齐防伪共享。
3. CAN/DBC 的 `(bus,id)` 查表与 Motorola 锯齿位序是硬约束；`std::optional`/`std::span` 提供类型安全的无效值与零拷贝帧视图。
4. OTA 必须「先校验、后激活、失败可回退」：保留当前/上一双版本与版本账本，任一步失败不能动当前版本。
5. 端侧 INT8 推理用 FP32 对照误差、用 `steady_clock` 测量延迟并防止编译器消除；真实 ONNX Runtime 封装结构与此同构。
6. 遥测断网续传靠 `device_seq` 单调序号与持久化队列；队列满要记账 `dropped`，`UNSYNCED` 时钟不伪造时间。
7. 交叉编译要关注 `-fno-exceptions`/`-fno-rtti` 兼容性、栈/内存预算与热路径零分配。

### 阶段验收清单

- [ ] 能写无堆固定容器与 `constexpr` 寄存器字段，并用 RAII 恢复寄存器现场（ex01、练习 1）
- [ ] 能实现 `std::atomic` acquire/release 的 SPSC 队列并解释内存序（ex02、练习 2）
- [ ] 能用 `std::span`/`std::optional` 实现 CAN/DBC 大小端编解码与越界拒绝（ex03、练习 3）
- [ ] 能实现 OTA 校验/激活/回滚状态机与版本账本（ex04、练习 4）
- [ ] 能实现 INT8 量化推理并报告与 FP32 的误差和延迟（ex05、练习 5）
- [ ] 能实现遥测批缓存、断网续传与丢弃计数（ex06、project `telemetry.hpp`）
- [ ] 能说清交叉编译与资源预算约束（3.7）
- [ ] 独立完成 [`project/`](./project/)：`make test`、`make demo` 退出码 0、`make clean` 零残留

### 跨语言对比

同主题的 C 版 [`../c/ph16-embedded-automotive-ai/`](../../c/ph16-embedded-automotive-ai/16-embedded-automotive-ai.md) 用裸指针/手动长度/`volatile`；C++ 版用 `std::array`/`std::span`/`std::optional`/`std::atomic`/RAII 把同一套位级与实时约束表达得更类型安全。Rust 的 `#![no_std]` + `atomic` + `Result` 走的是同一路线（可变性/所有权检查更强，但 `unsafe` 操作寄存器仍要自己写）。给 analysis/ 与 Tenet 的启示：**「零成本抽象 + 明确的资源/内存序/错误类型」是系统语言能进入车端与 AI Infra 的共同门票**。

### 动手练习

本阶段练习见 [`exercises/`](./exercises/)（题目在 README，参考实现 `sol-*` 先别看）：固定容器/寄存器（练习 1）、SPSC 滑窗（练习 2）、CAN/DBC 编解码（练习 3）、OTA 状态机（练习 4）、INT8 量化线性层（练习 5）。

### 阶段项目

本阶段综合项目见 [`project/`](./project/)：**edge_runtime**——CAN 编解码 → SPSC 滑窗 → INT8 打分 → 行程/DTC → OTA 激活/回滚 → 遥测断网续传，`make test`（5 组自测）与 `make demo`（2 段行程、13 次告警、OTA 三场景、遥测离线/在线）均已实测通过。建议完成练习后再动手。

### 下一阶段

[**ph23 向量检索与 AI 推理引擎阶段**](../ph23-vector-search-ai-inference/23-vector-search-ai-inference.md)（roadmap 第 23 节，C++ 路线收官）——本阶段练的是**车端/端侧的工程约束与推理封装**：固定内存、实时队列、协议编解码、OTA 回滚、遥测缓存、INT8 推理。下一阶段走向**服务端/库侧的 AI Infra 底层**：向量距离与 SIMD、HNSW/IVF/PQ 图索引、metadata filter、向量索引持久化、Faiss 阅读、KV Cache/batching 与 TensorRT plugin——本阶段的 INT8 量化、连续性布局与 `steady_clock` 实测方法会在那里放大成完整的检索与推理引擎能力。
