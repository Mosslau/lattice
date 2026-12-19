# examples —— C 语言嵌入式、车载与端侧 AI 基础阶段完整示例

本目录是主文档第 6 章示例 1~6 的完整可运行版，覆盖 roadmap ph16「学习内容」的六大块：MMIO 寄存器与位操作（ex01）、CAN 帧与 DBC 信号编解码（ex02）、环形缓冲与滑窗特征（ex03）、INT8 定点量化推理（ex04）、向量距离与 top-K（ex05）、行程状态机与 DTC 关联（ex06）。

验证环境（本机实测）：**Apple clang 17.0.0**（`cc`，macOS arm64）。全部 C 代码 `cc -Wall -Wextra -std=c11` 编译零警告，示例退出码 0；产物一律写 `/tmp/ph16c-ex/`，仓库零残留。

## 一键构建与运行

```bash
make all      # 构建并运行全部示例
make ex01-register-bitops   # 只构建某个
make clean    # 清理 /tmp/ph16c-ex
```

## 示例清单

| 组 | 文件 | 覆盖主题 | 输出要点（实测） |
|----|------|---------|------------------|
| ex01 | `ex01-register-bitops.c` | `volatile` MMIO 寄存器块、置位/清位/读字段、`_Static_assert` 宽度断言 | CTRL 配置后 `0x0000400d`（ENABLE=1 DIV=3 THRESH=64），清位后 `0x00004002` |
| ex02 | `ex02-can-dbc-decode.c` | 按 `(bus, id)` 查表、DBC 大端（Motorola 锯齿位号）与小端（Intel）位提取、factor/offset、越界无效、正向编码往返 | 车速帧 `00 1C 84 00 E2 04 00 00` → SP1=36.50 km/h、MOT_TEMP=85.00 C；同 ID `0x0AA` 在 bus0/bus1 解出不同含义；四轮轮速 32.40/32.50/31.90/32.20 全部往返一致；300 km/h 判 `valid=0` |
| ex03 | `ex03-ring-window.c` | 固定容量 2 的幂环形缓冲（head/tail 单调计数、无锁 SPSC 形态）、滑窗均值/最小/最大/方差 | 容量 8 压入 12 个值后 4 个被丢弃，弹出 8 个和为 28.0；窗口 4 在第 5 个样本输出 mean=13.000 min=11.0 max=15.0 std=1.581 |
| ex04 | `ex04-quant-int8.c` | 对称量化 `scale=max_abs/127`、int32 累加、反量化、饱和边界、int8 全连接层 | `q(x)` 与 `q(w)` 落盘情况；点积 float=1.457500 vs int8=1.452717（rel_err 0.33%）；2 输出层 abs_err 0.0013/0.0009 |
| ex05 | `ex05-vector-topk.c` | 行主序连续布局、L2/内积/Cosine、固定容量插入式 top-K（无堆分配） | query=(1,2,3,4) 时 L2 top3=id0/1/5，IP top3=id2/1/0，Cosine top3=id0/1/2 |
| ex06 | `ex06-trip-dtc.c` | 点火/熄火状态机、梯形积分里程、急加速阈值、DTC 归属当前行程（熄火态忽略） | 2 段行程：trip#1 里程 0.0778 km、急加速 1、DTC=P0301；trip#2 里程 0.0664 km、急加速 1、DTC=P0301；t=18 熄火态 P0420 被忽略 |

## 逐文件命令（可复现）

```bash
mkdir -p /tmp/ph16c-ex
cc -Wall -Wextra -std=c11 ex01-register-bitops.c -o /tmp/ph16c-ex/ex01 && /tmp/ph16c-ex/ex01
cc -Wall -Wextra -std=c11 ex02-can-dbc-decode.c -o /tmp/ph16c-ex/ex02 -lm && /tmp/ph16c-ex/ex02
cc -Wall -Wextra -std=c11 ex03-ring-window.c -o /tmp/ph16c-ex/ex03 -lm && /tmp/ph16c-ex/ex03
cc -Wall -Wextra -std=c11 ex04-quant-int8.c -o /tmp/ph16c-ex/ex04 -lm && /tmp/ph16c-ex/ex04
cc -Wall -Wextra -std=c11 ex05-vector-topk.c -o /tmp/ph16c-ex/ex05 -lm && /tmp/ph16c-ex/ex05
cc -Wall -Wextra -std=c11 ex06-trip-dtc.c -o /tmp/ph16c-ex/ex06 && /tmp/ph16c-ex/ex06
```

## 关键提醒

- **DBC 大端位序容易写错**：Motorola `@0` 的 `start_bit` 是 MSB 所在“位号”（`byte*8 + 字节内位号`, 字节内 bit7 为 MSB），取完一个字节的 bit0 后跳到下一字节 bit7（锯齿位号），不是简单的 `pos = 7 - p%8`。ex02 的注释给出了正确写法与标准答案（`0x0C1C=3100 → 31.00 km/h`）。
- **按 `(bus, id)` 而不是 `id` 查表**：ex02 演示了同名 ID 在两条总线上的不同定义。
- **INT8 累加必须用 int32**：8 位乘 8 位最大 16129，多个累加很容易溢出 int16。
- **量化误差可度量**：ex04 实测相对误差 0.33%，这是后续 Q10 端侧量化精度对比的最小模板。
