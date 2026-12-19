# C 语言 嵌入式、车载与端侧 AI 基础阶段

> 面向嵌入式、车载与端侧 AI 场景，把前 15 个阶段的 C 基本功收拢到「离硬件最近」的工程里：volatile 与 MMIO 寄存器、固定宽度与位操作、CAN/DBC 信号编解码、环形缓冲与滑窗特征、INT8 定点量化推理、向量距离 top-K 内核，以及行程状态机与 DTC 关联——全部在内存受限、无动态分配、无操作系统依赖的假设下完成。

## 1. 概述

本阶段是 C 学习路线的**终点阶段**（roadmap 第 16 节，共 16 节）。目标（roadmap §16）：**面向嵌入式、车载与端侧 AI 场景，掌握硬件位操作与无堆内存约束、CAN/DBC 信号编解码、环形缓冲实时特征、INT8 量化推理与向量距离内核**。ph12 给了字节序与二进制格式纪律，ph13 给了可靠 IO 与刷盘边界，ph14 给了跨语言 ABI，ph15 给了模块化与状态机方法论——本阶段把这些收拢成端侧常驻程序的基本件：寄存器、帧、缓冲、量化内核、状态机。project/ 的 `edge_can_monitor` 把它们串成「CAN 帧 → 解码 → 滑窗 → INT8 打分 → 行程汇总」的链路。

| 核心维度 | 覆盖内容 |
|----------|---------|
| 嵌入式 C 约束 | `volatile`、MMIO 寄存器读写、位域置位/清位/取值、`stdint.h` 固定宽度、`_Static_assert`、无堆静态分配 |
| 硬件抽象 | 寄存器块结构体、中断标志、主循环/状态机、环形缓冲区（SPSC 形态） |
| 车载 CAN | 8 字节帧、`(bus, id)` 查表、DBC 大端（Motorola 锯齿位号）与小端（Intel）位提取、factor/offset、越界无效 |
| 实时特征 | 固定窗口的均值/最小/最大/标准差、滑窗丢旧值策略 |
| 端侧 AI | 对称 INT8 量化、int32 累加、反量化、饱和边界、量化误差度量 |
| 向量检索内核 | L2 / 内积 / Cosine 距离、固定容量 top-K、行主序连续布局与缓存友好 |
| 行程与 DTC | 点火/熄火状态机、梯形积分里程、急加速计数、DTC 归属当前行程 |

这个阶段只涉及**单线程、单机、无外部依赖的嵌入式/端侧 C 代码**，**不涉及 RTOS 调度器内部与 DMA 驱动细节（属后续嵌入式方向）、不涉及真实硬件交叉编译工具链实操（示例在本机 `cc` 验证，交叉编译命令见 3.5）、不涉及完整 AUTOSAR/MISRA 认证流程（只借用其编码约束思想）、不涉及完整 DBC 语法解析器（只实现信号位提取与编解码核心）、不涉及大模型推理与 GPU（端侧只做小模型 INT8 内核，向量检索只做 CPU 标量 top-K；Faiss/HNSW/TensorFlow Lite 等生态在 C++ 路线 ph23 展开）**。与 ph12 的分工：ph12 讲通用二进制格式与 varint/CRC，本阶段的 DBC 位序与 CAN 帧是它在车载协议上的具体形态；与 ph14 的分工：ph14 讲 C ABI 边界，本阶段的量化内核和向量距离函数就是之后暴露给 Python/C++ 的典型函数。

## 2. 来源与演变

嵌入式 C 的历史几乎就是「用最小运行时直接控制硬件」的历史：1970 年代 C 语言从 UNIX 内核起步，1980 年代起 8/16 位微控制器（8051、PIC、AVR）让 C 成为固件主流；1990 年代 **CAN** 由 Bosch 提出并在 1991 年发布 CAN 2.0 规范，成为汽车电子事实标准；1994 年 **OBD-II** 与 2000 年代车载诊断规范（UDS/ISO 14229，2006）把 ECU 固件查询与 DTC 标准化；**DBC** 由 Vector 推动成为描述 CAN 信号的文本格式。端侧 AI 则是 2010 年代中后期的主线：2015 年 TensorFlow Lite 前后，**INT8 量化**成为 MCU 上跑神经网络的标准手段（定点乘加 + int32 累加 + 反量化），2017~2020 年 CMSIS-NN、TFLite Micro 等把卷积/全连接内核带进资源受限设备；向量检索的 **L2/Cosine/内积** 与 top-K 则来自 1990 年代的相似度检索和 2011 年后的 ANN 浪潮，标量暴力内核实现在嵌入式端同样常见（小库、低维、确定性延迟）。

| 版本/里程碑 | 年份 | 主要变化 |
|------|------|---------|
| C89 / C99 / C11 | 1989 / 1999 / 2011 | C11 提供 `_Static_assert`、`stdint.h` 定宽类型与匿名结构体，成为嵌入式常用基线 |
| CAN 2.0（Bosch） | 1991 | 广播式总线、11/29 位 ID、8 字节数据帧；汽车电子底座 |
| DBC（Vector 推广） | 1990s 起 | BO_ / SG_ 文本描述信号位序、factor/offset、单位；CAN 的「字典」 |
| OBD-II / UDS（ISO 14229） | 1996 / 2006 | 诊断服务与 DTC；固件版本查询（fingerprint）与故障码标准 |
| ARM Cortex-M 普及 | 2004 起 | 32 位 MCU 成为嵌入式主流，C 编译器与 CMSIS 生态成熟 |
| INT8 量化推理 | 2015 前后 | 对称量化 + int32 累加 + 反量化；MCU 上跑小模型成为标配 |
| TFLite Micro / CMSIS-NN | 2019 前后 | 无动态内存的端侧推理运行时与手写定点内核 |
| RISC-V 嵌入式生态 | 2010s 起 | 开放指令集 MCU，C 工具链（gcc/clang）进一步普及 |
| C11 | 2011 | 本文基线：定宽整数、`_Static_assert`、零开销静态分配 |

本文示例以 **C11** 为基线（与全库 ph09~ph15 同一口径），验证工具链为 **Apple clang 17.0.0**（`cc`，macOS arm64），全部代码 `cc -Wall -Wextra -std=c11` 零警告编译并真实运行；**文中数字均来自 examples/、exercises/、project/ 的实测输出**。真实车载工程通常还要叠加交叉编译（`arm-none-eabi-gcc`）、链接脚本、HAL 库与 MISRA 检查，但本阶段先把「语言层和硬件打交道的最小集」练对——这些在任何 MCU 上都不变。

## 3. 语法与参数

### 3.1 volatile 与 MMIO 寄存器

嵌入式程序直接读写外设寄存器，地址上的值可能被硬件（而不是代码）改变。**`volatile` 告诉编译器：每次读写都必须真实发生，不能缓存到寄存器、不能消除重复读、不能重排到看不见的地方**。但 volatile **不等于原子/同步**——多核或中断共享计数还需要内存屏障和原子操作（本阶段单线程示例只把它用作可见性模拟，注释中明确声明）。

最小寄存器抽象（examples/ex01）：

```c
typedef struct {
    volatile uint32_t regs[4];   /* CTRL / STATUS / INT_EN / INT_FLAG */
} mmio_block_t;

_Static_assert(sizeof(uint32_t) == 4, "寄存器必须按 32 位访问");
_Static_assert(sizeof(mmio_block_t) == 16, "寄存器块布局与硬件约定一致");

static inline void reg_set_bit(volatile uint32_t *reg, unsigned bit) {
    *reg |= BIT(bit);            /* 置位：只把目标位置 1 */
}
static inline void reg_clear_bit(volatile uint32_t *reg, unsigned bit) {
    *reg &= ~BIT(bit);           /* 清位：只把目标位清 0 */
}
static inline uint32_t reg_read_field(volatile uint32_t *reg, uint32_t mask,
                                      unsigned shift) {
    return (*reg >> shift) & mask;
}
```

实测（ex01）：`CTRL` 写入 `ENABLE=1 / DIV=3 / THRESH=64` 后为 `0x0000400d`（bits `...0100000000001101`），置 MODE 后 `0x0000400f`，清 DIV 与 ENABLE 后 `0x00004002`——**整个过程中 THRESH 字段始终没被误改**，这就是位掩码纪律的价值。

三个常见坑：

1. **读-改-写不是原子的**：`*reg |= bit` 编译成 load/modify/store，若中断或另一核在中途改同一寄存器会丢更新（本阶段单线程无此问题，写驱动时需关中断/用原子指令）。
2. **位域（bitfield）布局由编译器决定**：跨编译器/架构不保证稳定，协议字段别用 C `struct` 位域，改用显式移位掩码（DBC 解码同理）。
3. **`volatile` 不保证顺序**：外设寄存器（如清中断标志）的顺序需要内存屏障或编译器屏障。

### 3.2 CAN 帧与 DBC 信号位序

CAN 一帧在软件里就是 `(bus, id, data[8])`。数据本身没有含义，必须查 DBC：**信号 = 起始位 + 长度 + 位序 + 符号 + factor/offset + 范围**。核心难点是两种位序：

- **Intel `@1`（小端）**：`start_bit` 是最低位（LSB）的位号；字节内从 bit `p%8` 开始向高位走，然后进入下一个字节（`byte = p/8, pos = p%8`）。
- **Motorola `@0`（大端）**：`start_bit` 是最高位（MSB）所在的“位号”（按字节内 bit7 为高位）；字节内从 `p%8` 往 0 走，走到 0 后跳到下一字节的 bit7——即“锯齿位号”，**不是简单的 `7 - p%8`**。

```c
/* Motorola 大端取 length 位原始值（examples/ex02） */
static uint64_t extract_bits_be(const uint8_t frame[8], unsigned start, unsigned len) {
    uint64_t raw = 0;
    unsigned p = start;
    for (unsigned i = 0; i < len; ++i) {
        raw = (raw << 1) | ((frame[p / 8] >> (p % 8)) & 1u);
        p = (p % 8 == 0u) ? p + 15u : p - 1u;   /* 字节内 bit0 之后跳到下一字节 bit7 */
    }
    return raw;
}
```

物理值换算：`phys = raw * factor + offset`。有符号信号（`@0-` / `@1-`）需要符号扩展：若最高位为 1，`raw |= (~0ULL << length)`。编码是逆过程：`raw = llround((phys - offset) / factor)`，再按位序写回 8 字节。

**查表键必须是 `(bus, id)`**：ex02 实测同一个 `0x0AA` 在 bus 0 上是四轮轮速 `VSC1F01`，在 bus 1 上是车身 `BODY_0AA`（`DOOR_OPEN`），只按 ID 查会把两路信号混成一条。ex02 实测输出：

```text
帧 1（bus0 0x0B4）：raw 00 1C 84 00 E2 04 00 00
  SP1      valid=1 phys=36.50 km/h        （Motorola 大端 16 位，factor 0.01）
  MOT_TEMP valid=1 phys=85.00 C           （Intel 小端 16 位，factor 0.1, offset -40）
帧 3（bus0 0x0AA 四轮轮速）：raw 0C A8 0C B2 0C 76 0C 94
  VXFL 32.40 / VXFR 32.50 / VXRL 31.90 / VXRR 32.20 全部与期望一致
越界：300 km/h 原始值 30000 -> valid=0（DBC 范围 0..250 拦截）
```

### 3.3 环形缓冲区与滑窗特征

端侧程序不能为每个采样动态分配内存，采样流用**固定容量环形缓冲区**承接。容量取 2 的幂，槽位 `head & (CAP-1)`；`head`/`tail` 用单调递增的 64 位计数，`head - tail` 就是元素个数——满和空的判定都不需要浪费一个槽位：

```c
bool ring_push(ring_t *r, double v) {
    if (ring_count(r) == RING_CAP) return false;   /* 满则丢新值，由上层决定策略 */
    r->data[r->head & RING_MASK] = v;
    r->head = r->head + 1u;
    return true;
}
```

单生产者只写 `head`、单消费者只写 `tail` 时，这是 SPSC 无锁队列的形态（多核下需要 `stdatomic` 的 acquire/release 或内存屏障；本阶段单线程示例用 `volatile` 模拟可见性，C++ 版 ph22 会换成 `std::atomic`）。实测（ex03）：容量 8 连续 push 12 个值，前 8 个成功、后 4 个返回 FULL；全部弹出和 28.0 与压入和一致，ring 回到空。滑窗统计（大小 4，流 10/12/11/15/14）第 5 个样本输出 `mean=13.000 min=11.0 max=15.0 std=1.581`——更新滑窗只要「丢最旧 + 加最新」，均值/方差可用累计量或直接重算（窗口小，重算 O(W) 在端侧可接受且无累积误差）。

### 3.4 INT8 定点量化推理

端侧没有 FPU 或要求确定性延迟时，把模型权重和输入量化为 int8：

- **对称量化**：`scale = max_abs / 127`，`q = clamp(llround(x / scale), -127, 127)`
- **乘加**：`acc += (int32_t)q_w[i] * (int32_t)q_x[i]`（int8×int8 最大 16129，必须用 32 位累加，int16 会溢出）
- **反量化**：`y = acc * w_scale * x_scale`

```c
static int8_t sat_int8(int32_t v) {
    if (v > 127) return 127;
    if (v < -127) return -127;
    return (int8_t)v;
}
```

实测（ex04）：8 维输入/权重点积，float=1.457500，int8 反量化=1.452717，绝对误差 0.004783、相对误差 0.33%；2 输出层的两个输出误差分别 0.0013 与 0.0009。这给出量化推理的度量纪律：**不是“能不能跑”，而是“误差是否在可接受范围”**——Q10 端侧部署里的精度对比报告就是这条思路的放大。

### 3.5 向量距离内核与 top-K

向量检索的最小内核是距离函数 + top-K 选择。数据用**行主序连续布局**（向量 i 的第 d 维在 `data[i * DIM + d]`），连续访问对缓存与编译器自动向量化都友好：

```c
static double l2_sq(const float *a, const float *b) {
    double s = 0.0;
    for (unsigned d = 0; d < DIM; ++d) {
        double diff = (double)a[d] - (double)b[d];
        s += diff * diff;
    }
    return s;
}
```

- **L2**：越小越相似；**内积 IP** / **Cosine**：越大越相似（Cosine 对零向量返回 0，避免除零）。
- **top-K**：K 很小时用固定容量插入排序（栈上 `hit_t hits[K]`），无需 `qsort` 或堆分配，输出确定；K 更大或流式场景再换最大堆。
- **SIMD**：先有连续布局，再谈手写 intrinsics 或依赖 `-O3` 自动向量化；C++ 路线 ph23 有完整 SIMD 对照实验，本阶段先把标量基线写对。

实测（ex05）：query=(1,2,3,4)，6 个 4 维向量，L2 top3 = id0(0.0000) / id1(0.0700) / id5(29.0000)；IP top3 = id2(70.0000) / id1(31.0000) / id0(30.0000)；Cosine top3 = id0(1.000000) / id1(0.999428) / id2(0.842701)。注意 id0 与 id1 的 L2/IP/Cosine 排序差异直观展示了三种度量的语义差别。

### 3.6 行程状态机与 DTC 关联

车载数据的业务口径落在状态机上：**点火 → 行程开始；熄火 → 行程结束；DTC 事件归属当前活跃行程；熄火状态下的 DTC 不归属任何行程**。里程用梯形积分 `avg_speed * dt(h)`，急加速用 `((v2 - v1) / 3.6) / dt > 3.0 m/s²` 计数。

```c
void trip_step(trip_tracker_t *tr, double t, double speed_kmh,
               bool ignition, const char *dtc) {
    if (!tr->running && ignition) begin(tr, t);
    if (tr->running && tr->prev_ign && tr->have_prev) {
        double dt = t - tr->prev_t;
        tr->cur.distance_km += 0.5 * (tr->prev_speed + speed_kmh) * (dt / 3600.0);
        double acc = ((speed_kmh - tr->prev_speed) / 3.6) / dt;
        if (acc > 3.0) tr->cur.rapid_accel++;
    }
    if (tr->running && dtc && *dtc && tr->cur.dtc[0] == '\0') tr->cur.dtc = dtc;
    if (tr->running && !ignition) finish_cur(tr, t);
    /* 更新 prev_t / prev_speed / prev_ign / have_prev */
}
```

实测（ex06）：两个行程分别 `trip#1 里程=0.0778 km 最高=40.0 急加速=1 DTC=P0301`、`trip#2 里程=0.0664 km 最高=45.0 急加速=1 DTC=P0301`；t=18 熄火态下的 `P0420` 输出 `[忽略] ... 不归属任何行程`。

### 3.7 交叉编译与资源预算（概念）

本机示例用 `cc` 验证逻辑，真实 MCU 工程还要叠加工具链差异，但不改变本阶段的代码纪律：

```bash
# 典型交叉编译形态（本环境未执行，仅示意）
arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -Os -ffreestanding -Wall -Wextra \
  -c dbc.c -o dbc.o
```

- **禁止堆分配**：嵌入式常用静态数组/内存池；本阶段所有示例无 `malloc`。
- **固定宽度类型**：协议/寄存器一律 `uint8_t/uint16_t/uint32_t`，不用 `int/long` 猜宽度。
- **栈深度预算**：大数组放 `.bss`/静态区；递归在 MCU 代码里要谨慎（栈很小）。
- **编译器差异**：位序、`char` 是否有符号、结构体对齐都依赖平台——协议解析显式按字节移位，不依赖 `memcpy` 到结构体。

## 4. 底层原理

### 4.1 volatile、内存可见性与内存屏障

`volatile` 只约束编译器：每次访问都生成真实 load/store，不合并、不删除、不改写顺序暴露给硬件。但它**不防止 CPU 乱序执行**、也不保证与其他线程/中断的原子性。工程上的层次是：

| 手段 | 约束谁 | 典型用途 |
|---|---|---|
| `volatile` | 编译器 | MMIO 寄存器、中断标志轮询 |
| 编译器屏障（`asm volatile("" ::: "memory")`） | 编译器重排 | 外设操作之间的顺序 |
| `stdatomic` / 硬件原子指令 | CPU 与编译器 | SPSC 队列的 acquire/release、多核共享计数 |
| 关中断 | 中断与主循环 | 中断与主循环共享的小临界区 |

本阶段用 `volatile` 模拟寄存器与环形缓冲的可见性；C++ 路线 ph22 用 `std::atomic` 把 SPSC 做对。

### 4.2 CAN/DBC 位序为什么会踩坑

DBC 的 `start_bit` 语义依赖 byte order：Intel 是 LSB 位号（位号递增），Motorola 是 MSB 位号（锯齿递减）。两种定义历史不同（Intel 从位域编号出发，Motorola 从字节内 MSB 编号出发），结果就是**同一个 `start_bit=7, length=16` 在两种位序下取的是不同字节区**。验证方法很朴素——拿手工算好的标准答案（如 `0x0C 0x1C = 3100 -> 31.00 km/h`）比对；实测中我把 Motorola 错写成 `pos = 7 - p%8` 就立刻解出 0，修正为锯齿位号后才与标准答案一致。真实工程的第二道坑是**同 ID 多总线**，按 `(bus, id)` 分组是硬纪律，不是可选优化。

### 4.3 环形缓冲的无锁条件与容量选择

- 容量取 2 的幂，`& (CAP-1)` 代替取模，在 MCU 上省除法。
- `head`/`tail` 单调递增（uint64 不回绕到冲突范围内），`count = head - tail`；写者只改 `head`、读者只改 `tail`，天然无竞争。
- 满时策略二选一：丢新值（本示例）或覆盖最旧值（实时流控常用）；**策略必须写进注释和验收**。
- 缓冲区元素大小决定内存预算：`RING_CAP * sizeof(double)` 对 16 槽即 128 字节，完全可控。

### 4.4 INT8 量化的误差来源

量化误差来自四处：① 缩放因子 `scale` 的位数（每张量/每通道不同会带来不同误差）；② 舍入（`llround` 最近 vs 截断）；③ 饱和截断（超出 ±127 的权重/激活）；④ 反量化时的浮点乘加顺序。工程上的控制手段：每层/每通道 scale、校准集选最大绝对值、int32 累加避免中间溢出、用相对误差与任务指标双口径验收。**不要用“int8 和 float 看起来差不多”作为验收证据**——ex04 的 `abs_err=0.004783 rel_err=0.33%` 才可复现、可比较。

### 4.5 向量距离与 top-K 的复杂度账

暴力检索 `N` 条 `D` 维向量：时间 `O(N·D)`，空间 `O(N·D)`；top-K 插入维护 `O(K)` 每次，总计 `O(N·D + N·K)`。K 很小时（本阶段 K≤8）栈上插入排序优于堆和全排序；N 到数千以上、D 到数百时，性能主要由距离内核与内存布局决定——**先是行主序连续访问，再是降低精度（float→int8），最后才是 SIMD 内建**。L2 与 Cosine 的差别不只是公式：Cosine 需要两次范数计算（除非预归一化，归一化后 `cos = dot`），这也是工程里常把向量预先 L2 归一化的原因。

## 5. 使用场景

| 场景 | 用什么 | 对应示例/项目 |
|---|---|---|
| MCU 外设驱动配置 | 位掩码读写 `volatile` 寄存器 | ex01、练习 1 |
| 车机/网关 CAN 帧解析 | `(bus,id)` 查表 + DBC 位序 + factor/offset | ex02、练习 3、project `dbc.c` |
| 实时信号采集与特征 | 环形缓冲 + 滑窗均值/方差/最值 | ex03、练习 2、project `ring.c` |
| 端侧小模型推理 | INT8 量化 + int32 累加 + 反量化 | ex04、练习 4、project `quant.c` |
| 小库向量检索/相似度 | L2/Cosine/IP + top-K | ex05、练习 5 |
| 行程/工况/故障码事件 | 状态机 + 事件归属 + 规则阈值 | ex06、project `trip.c` |
| 车端数据链路原型 | 以上全部串联 | project `edge_can_monitor` |

**不适合用 C 的地方**：模型训练与评估脚本（Python 生态）、复杂文本/JSON 配置解析（用 C++ 或上层语言）、需要大量动态数据结构的服务端逻辑。C 的位置是**资源受限、延迟确定、直接碰硬件的部分**；这些内核通过 C ABI 暴露给上层（ph14），正好衔接 Q9/Q10 的 C++ 端侧推理与 Python 离线评估。

## 6. 代码示例

全部代码已在本环境编译运行，命令与输出见 [`examples/README.md`](./examples/README.md)；本节引用的数字均为实测。

### 示例 1：MMIO 寄存器与位操作（ex01）

见 3.1。要点：`volatile uint32_t` 寄存器块 + `_Static_assert` 布局断言 + 置位/清位/字段读写函数。输出 CTRL `0x0000400d → 0x0000400f → 0x00004002`，字段值为 `ENABLE=1 DIV=3 THRESH=64`。

### 示例 2：CAN 帧与 DBC 解码（ex02）

见 3.2。要点：Motorola 锯齿位号与 Intel 位号的双向提取/写入、有符号扩展、`(bus,id)` 查表、越界无效判定。实测四轮轮速 32.40/32.50/31.90/32.20 完全往返，同 ID 跨总线正确区分，300 km/h 被范围拦截。

### 示例 3：环形缓冲与滑窗（ex03）

见 3.3。要点：容量 8 的 SPSC 形态、满/空判定、滑窗均值/最值/方差。实测 12 次 push 后 4 次 FULL，弹出和 28.0；滑窗 `mean=13.000 std=1.581`（t=4）。

### 示例 4：INT8 量化推理（ex04）

见 3.4。要点：对称量化、饱和、int32 累加、反量化误差。实测 float=1.457500 vs int8=1.452717（0.33%），2 输出层误差 0.0013/0.0009。完整代码见 `examples/ex04-quant-int8.c`。

### 示例 5：向量距离与 top-K（ex05）

见 3.5。要点：L2/IP/Cosine、零向量保护、固定容量插入排序。实测 L2 top3 = 0/1/5，IP top3 = 2/1/0，Cosine top3 = 0/1/2。

### 示例 6：行程与 DTC（ex06）

见 3.6。要点：点火/熄火状态机、梯形积分里程、急加速计数、DTC 归属与熄火态忽略。实测 2 段行程与 DTC 归属正确，输出 `验证: ... OK`。

## 7. 总结

### 关键要点

1. `volatile` 保证“每次都真实读写”，但不保证原子性/时序；MMIO 寄存器用位掩码读写并保留无关位，布局用 `_Static_assert` 钉死。
2. DBC 大端（Motorola）是锯齿位号（MSB 起始，字节内 7→0 后跳下一字节 7），小端（Intel）是位号递增；`start_bit` 语义随 byte order 变，必须用手工标准答案验证。
3. 查表键是 `(bus, id)` 不是 `id`；物理值 = 原始值 × factor + offset，越界判无效而不是硬解。
4. 环形缓冲固定容量、2 的幂掩码、单调 head/tail 计数；满策略（丢新/覆盖旧）必须显式并写入验收。
5. INT8 量化：对称 scale、int32 累加、饱和截断、反量化误差度量；误差指标比“跑通”更有价值。
6. 向量距离内核：先连续布局与标量正确，再谈 SIMD；K 小用栈上插入 top-K，Cosine 注意零向量与预归一化。
7. 行程状态机把点火/熄火、里程积分、急加速、DTC 归属做成确定性规则；熄火态 DTC 不归属任何行程。

### 阶段验收清单

- [ ] 能解释 `volatile` 约束的是编译器而非 CPU，并写出置位/清位/字段读写函数（3.1、练习 1）
- [ ] 能用位掩码验证寄存器字段读写不误伤相邻位，并用 `_Static_assert` 检查布局（ex01）
- [ ] 能手写 DBC Motorola/Intel 两种位序的提取与写入，并用标准答案验证（3.2、练习 3）
- [ ] 能按 `(bus, id)` 查表并正确拒绝越界/错总线（ex02、project `dbc.c`）
- [ ] 能实现无堆环形缓冲、滑窗统计与满队列策略（3.3、练习 2）
- [ ] 能实现 INT8 量化点积/线性层，并报告与 FP32 的误差（3.4、练习 4）
- [ ] 能实现 L2/内积/Cosine 与固定容量 top-K（3.5、练习 5）
- [ ] 能实现行程状态机、里程积分、急加速与 DTC 归属规则（3.6、project `trip.c`）
- [ ] 能说清交叉编译与资源预算（静态分配、无堆、固定宽度）（3.7）
- [ ] 独立完成 [`project/`](./project/)：`make test` 与 `make demo` 退出码 0、`make clean` 零残留

### 动手练习

本阶段练习见 [`exercises/`](./exercises/)（题目在 exercises/README.md，参考实现 `sol-*` 先别看），共 5 题：寄存器字段读写（练习 1）/ 环形缓冲与滑窗（练习 2）/ CAN/DBC 编解码（练习 3）/ INT8 量化线性层（练习 4）/ 向量距离 top-K（练习 5）。卡住时回看 examples/ 对应文件的手法。

### 阶段项目

本阶段综合项目见 [`project/`](./project/)：**edge_can_monitor**——CAN 正向编码/解码 → 环形缓冲滑窗 → INT8 量化打分 → 行程状态机/DTC 汇总，`make test`（四组自测）与 `make demo`（2 段行程、13 次告警）均在本机实测通过。建议完成练习后再动手。

### 下一阶段

**本阶段是 C 学习路线的终点（roadmap 第 16 节，其后只有「附录：阶段性项目验收标准」与推荐路线，不再有新编号阶段）**。C 路线走完 ph01~ph16，落点是「写可维护、可移植、离硬件近的系统级 C 代码」。之后可按方向深入：RTOS（FreeRTOS/Zephyr）与驱动、MISRA/AUTOSAR 工程实践、手写 SIMD/NEON 优化、以及通过 C ABI 进入 C++/Rust/Python 的高性能推理与向量检索系统（对应 C++ 路线 ph22 嵌入式/车载/端侧 AI 与 ph23 向量检索与 AI 推理引擎）。
