# ph16 阶段项目：edge_can_monitor —— 车载 CAN 解码 → 滑窗特征 → INT8 打分 → 行程汇总

> 对应 roadmap ph16「推荐项目」中的「车载 CAN 帧解码与行程检测器」+「端侧 AI 滑窗特征 + INT8 推理 CLI」。把本阶段六块能力串成一条可运行链路：**DBC 编解码 → 环形缓冲滑窗 → INT8 量化打分 → 行程状态机/DTC**。项目只依赖 C11 + libm，产物全部在 `/tmp/ph16c-proj/`，仓库零残留。

## 需求

实现一个命令行工具 `edge_can_monitor`，提供两个子命令：

- `test`：模块自测套件（环形缓冲/滑窗、DBC 编解码、INT8 打分、行程/DTC 四组断言）
- `demo`：跑一段 1 Hz 合成驾驶剧本——每秒把车速与点火状态正向编码成 CAN 帧，再按 `(bus, id)` 解码回来，送入滑窗统计与 INT8 打分，最后输出行程汇总与 DTC
- 模块划分：
  - `ring.h/c`：容量 16（2 的幂）环形缓冲、`ring_stats` 均值/最小/最大/标准差
  - `dbc.h/c`：极简信号字典，`SP1`（bus0 `0x0B4` 大端 16 位 factor 0.01）、`IGN`（bus0 `0x1A0` 1 位）；按 `(bus, id)` 查表，越界/错总线拒绝
  - `quant.h/c`：固定 4 维特征（窗口均值/标准差/最大值/相邻加速度）→ INT8 量化 → int32 点积 → 反量化打分，分数 > 15 判告警
  - `trip.h/c`：点火/熄火行程状态机、梯形积分里程、急加速计数、DTC 归属当前行程（熄火状态忽略）
  - `main.c`：CLI 与演示剧本

## 验收标准

- [x] `make` 零警告（`-Wall -Wextra -std=c11 -O2`，Apple clang 17.0.0 实测）
- [x] `make test` 退出码 0，输出 `ph16-c-project OK`（实测四组自测通过：ring mean=11.50；speed=36.50 往返；score=25.7285 alert=1；trips=2 dtc1=P0301）
- [x] `make demo` 退出码 0：2 段行程（trip#1 里程 0.0525 km / 最高 42.0 / 急加速 2 / DTC=P0301；trip#2 里程 0.0619 km / 最高 48.0 / 急加速 1 / DTC=(none)），告警 13 次，输出 `ph16-c-project demo OK`
- [x] 同 ID 不同总线、越界编码、熄火态 DTC 均在 `test` 中被断言拒绝/忽略
- [x] `make clean` 删除 `/tmp/ph16c-proj`，仓库无产物

## 验证

```bash
make            # 1. 构建到 /tmp/ph16c-proj/edge_can_monitor
make test       # 2. 模块自测
make demo       # 3. 合成驾驶剧本流水线演示
make clean      # 4. 清理
```

## 与后续路线的接口

- 本项目的 `dbc.c` 就是 Q1 项目 A「CAN 日志 → 标准信号」的最小 C 版；换成真实 DBC 表时可把信号描述从代码常量改为解析出的表，解码逻辑不变。
- `quant.c` 是 Q10 端侧 AI（ONNX/INT8 部署）的最小内核形态：量化、int32 累加、反量化、误差对比四步完全同构。
- `trip.c` 的 DTC 归属规则直接对应 `engineering/vehicle-telematics-platform/q11-q12/telemetry_v1.proto` 中的 `VehicleEvent` / `DtcStatus` 语义：事件必须带 `trip_id`，熄火态 DTC 不归属行程。
