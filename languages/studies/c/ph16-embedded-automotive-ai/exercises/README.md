# exercises —— C 语言嵌入式、车载与端侧 AI 基础阶段练习

> 先自己做，再对照 sol-* 参考实现。每题标注难度（★~★★★）。

五题与 roadmap ph16「练习」一一对应：MMIO 寄存器字段读写（练习 1）、环形缓冲 + 滑窗统计（练习 2）、CAN/DBC 信号编解码（练习 3）、INT8 量化线性层（练习 4）、向量距离 top-K（练习 5）。共同纪律：`-Wall -Wextra -std=c11` 零警告、失败用断言/退出码体现、产物写 /tmp。

## 练习 1：MMIO 寄存器字段读写（★）

- **目标**：用位掩码宏实现 `FIELD_GET / FIELD_SET`，保证改一个字段不影响相邻位
- **要求**：定义 `FIELD_MASK(width)`、`FIELD_GET(reg, shift, width)`、`FIELD_SET(reg, shift, width, value)`；验证置位、清位、翻转；超宽值被掩码截断；用 `volatile uint32_t` 模拟寄存器
- **验收**：`ctrl` 组合出 `0x29`，改分频后为 `0x0D`，写 `0xFF` 到 4 位字段后为 `0x3D`；全部断言通过退出码 0
- **提示**：`FIELD_SET` 要先清后写：`(reg & ~(mask << shift)) | ((value & mask) << shift)`，不要用有副作用的表达式

参考实现：[`sol-01-register-fields.c`](./sol-01-register-fields.c)

## 练习 2：环形缓冲区 + 滑窗统计（★★）

- **目标**：实现固定容量 8 的环形队列（无动态内存）与基于它的均值/最大值统计
- **要求**：容量取 2 的幂，`head/tail` 单调计数；满时 push 失败、空时 pop 失败；提供按偏移 peek 以便遍历窗口；实现 `window_mean` 与 `window_max`
- **验收**：压满 8 个后 mean=3.5 max=7；弹出 4 个后 mean=5.5 max=7；再压入 100 后 max=100；全部断言通过
- **提示**：`head & (CAP-1)` 取槽位；`head - tail` 即元素个数；空窗口最大值约定返回 -1

参考实现：[`sol-02-ring-window.c`](./sol-02-ring-window.c)

## 练习 3：CAN/DBC 信号编解码（★★★）

- **目标**：实现同时支持 big-endian（Motorola）与 little-endian（Intel）、有符号/无符号、factor/offset 与范围校验的 CAN 信号编解码
- **要求**：按 `(bus, id)` 与信号名查表；`SP1` 大端 16 位 factor 0.01；`TORQ` Intel 小端 12 位有符号 factor 0.5 offset -20；同 ID 不同总线上的 `DOOR` 不得混淆；越界编码返回失败；同帧多信号编码互不干扰
- **验收**：手工标准答案 `0x0C 0x1C → 31.00 km/h` 解码正确；SP1 88.25 与 TORQ -35.50 同帧编码后解码一致；越界拒绝；全部断言通过
- **提示**：Motorola 锯齿位号：起始位是 MSB；字节内从 `p%8` 向 0 走，到 0 后 `p += 15` 到下一字节 bit7。有符号扩展用 `raw | (~0ULL << length)`（注意 length < 64）

参考实现：[`sol-03-can-codec.c`](./sol-03-can-codec.c)

## 练习 4：INT8 量化线性层（★★）

- **目标**：实现 8 输入 × 3 输出的 int8 量化全连接层并对比浮点结果
- **要求**：输入/每个输出行各自计算 `scale = max_abs/127`；`int32_t` 累加；反量化 `acc * sx * sw`；饱和函数 `q8` 把超范围值夹到 ±127；误差超过 `1% × (|ref|+1)` 判失败
- **验收**：三行输出实测误差 0.00055/0.00181/0.00016，断言通过；`q8(1e6)=127`、`q8(-1e6)=-127`
- **提示**：`llround` 需要 `-lm`；不要给每行权重共用一个 scale（那会增大误差）

参考实现：[`sol-04-quant-layer.c`](./sol-04-quant-layer.c)

## 练习 5：向量距离与 top-K（★★）

- **目标**：实现 L2、内积、Cosine 三种距离与固定容量 top-K（K=2）
- **要求**：数据行主序连续存放；Cosine 对零向量返回 0 且不除零；top-K 用插入保持有序（L2 升序、Cosine 降序），不调用 `qsort`、不动态分配
- **验收**：给定 5 个 3 维向量，L2 top2 = id1(0.0200) / id0(0.8200)；Cosine top2 = id1(0.9939) / id3(0.9939)；零向量分数 0；全部断言通过
- **提示**：插入时先找第一个“比新值差”的位置，再整体后移；注意并列分数保持插入顺序

参考实现：[`sol-05-vector-search.c`](./sol-05-vector-search.c)

## 参考实现验证状态

所有 `sol-*` 已在本机 Apple clang 17.0.0 下 `cc -Wall -Wextra -std=c11` 零警告编译，运行退出码 0：

```bash
for f in sol-*.c; do
  cc -Wall -Wextra -std=c11 "$f" -o "/tmp/ph16c-${f%.c}" -lm && "/tmp/ph16c-${f%.c}"
done
```
