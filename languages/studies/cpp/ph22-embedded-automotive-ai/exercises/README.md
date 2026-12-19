# exercises —— C++ 嵌入式、车载与端侧 AI 工程阶段练习

> 先自己做，再对照 sol-* 参考实现。每题标注难度（★~★★★）。

五题与 roadmap ph22「练习」一一对应：固定容量容器 + 寄存器字段（练习 1）、SPSC 环形缓冲 + 滑窗（练习 2）、CAN/DBC 编解码（练习 3）、OTA 状态机与回滚（练习 4）、INT8 量化线性层（练习 5）。通用验收基线：`clang++ -std=c++20 -Wall -Wextra` 零警告、断言全绿、退出码 0；产物写 `/tmp`，仓库零残留。

## 练习 1：固定容量容器 + 寄存器字段（★）

- **目标**：写一个无堆分配的 `FixedStack<T,N>` 与 constexpr 寄存器字段 `Field{shift,width}`（`get/set/mask`）
- **要求**：栈满 push 返回 false、空 pop 返回 false；寄存器 `set` 只改目标字段，不碰相邻位；用 `static_assert` 校验掩码宽度；超宽值被截断
- **验收**：栈容量 3 的压入/弹出顺序正确；`reg` 依次为 `0x29 → 0x0D → 0x3D(字段截断)` 且 enable 位保持；参考实现 `sol-01-fixed-container.cpp`

## 练习 2：SPSC 环形缓冲 + 滑窗（★★）

- **目标**：用 `std::atomic` 写单生产者单消费者环形队列（容量 8），并验证满/空/顺序与窗口统计
- **要求**：容量 2 的幂掩码；head/tail 用 acquire/release 语义；满时 push 返回 false；支持遍历当前内容求均值/最大值（或 pop 统计）
- **验收**：压满 8 后第 9 个失败；弹出前 4 个后剩余和 = 4+5+6+7，再压 100 后和 = 122、最大 = 100；参考实现 `sol-02-spsc-window.cpp`

## 练习 3：CAN/DBC 编解码（★★★）

- **目标**：用 `std::span<const uint8_t,8>` 做帧视图，实现 Motorola 大端与 Intel 小端、有符号扩展、factor/offset 与范围检查
- **要求**：标准答案 `0x0C 0x1C → 31.00 km/h`；SP1(大端 16 位 factor 0.01)、TORQ(Intel 小端 12 位有符号 factor 0.5 offset -20)、同 ID 不同总线 DOOR；越界编码拒绝；按 `(bus,id,name)` 匹配
- **验收**：SP1 88.25 与 TORQ -35.50 同帧编码往返一致；越界 300/200 被拒；返回 `std::optional` 的无效判定生效；参考实现 `sol-03-can-dbc.cpp`

## 练习 4：OTA 状态机与回滚（★★）

- **目标**：实现 OTA 客户端：校验和→验签→兼容性→激活→失败回滚；保留当前/上一可用版本与账本
- **要求**：CRC/签名/兼容性任一失败不改变当前版本；激活失败标记 `RolledBack` 且仍运行旧版本；手动 `rollback()` 切回上一版本；记录每次结果
- **验收**：v1.0.0 起步 → v1.1.0 激活成功（previous=v1.0.0）→ v1.2.0 激活失败回滚（当前仍 v1.1.0）→ 三种拒绝路径 → 手动回滚到 v1.0.0，账本 3 条；参考实现 `sol-04-ota-rollback.cpp`

## 练习 5：INT8 量化线性层（★★）

- **目标**：实现 8 输入 × 3 输出的 INT8 量化线性层与 FP32 结果对比
- **要求**：输入与每行权重各自 `scale=max_abs/127`；`std::int32_t` 累加；反量化 `acc * sx * sw + bias`；饱和 `std::clamp(...,-127,127)`；误差超 `1% × (|ref|+1)` 判失败
- **验收**：三行误差分别 0.00055 / 0.00181 / 0.00016；`qx[3]==127`；`xq.scale == 1.2/127`；参考实现 `sol-05-quant-infer.cpp`

## 参考实现验证状态

所有 `sol-*` 已在本机 Apple clang 17.0.0 下 `clang++ -std=c++20 -Wall -Wextra` 零警告编译，运行退出码 0：

```bash
for f in sol-*.cpp; do
  clang++ -std=c++20 -Wall -Wextra "$f" -o "/tmp/ph22-${f%.cpp}" && "/tmp/ph22-${f%.cpp}"
done
```
