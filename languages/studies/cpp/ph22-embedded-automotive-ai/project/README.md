# ph22 阶段项目：edge_runtime —— 车端运行平台原型

> 对应 roadmap ph22「推荐项目」中的「车端运行平台原型」+「OTA 客户端状态机」+「简化推理封装」。把本阶段能力串成一条车端闭环：**CAN 编解码 → SPSC 滑窗特征 → INT8 打分 → 行程/DTC → OTA 激活/回滚 → 遥测批缓存与断网续传**。纯 C++20 标准库，无第三方依赖；产物全部落在 `/tmp/ph22-proj/`，仓库零残留。

## 需求

实现 `edge_runtime` 命令行工具：

- `test`：模块自测（SPSC/滑窗、DBC、INT8 打分、OTA、遥测五组断言）
- `demo`：1 Hz 合成驾驶剧本（21 个采样、两段行程）——每秒把车速/点火正向编码成 CAN 帧再解码，送入滑窗与 INT8 打分；随后演示 OTA 成功升级 / 激活失败回滚 / CRC 拒绝，以及遥测离线缓存与在线按序补传
- 模块：
  - `dbc.hpp`：`std::span<const uint8_t,8>` 帧视图；SP1（bus0 `0x0B4` 大端）与 IGN（bus0 `0x1A0`）；越界/错总线返回 `std::nullopt`
  - `ring.hpp`：`SpscRing<T,Cap>`（`std::atomic` acquire/release、缓存行对齐、容量 2 的幂、`for_each` 只读遍历）+ `window_stats`
  - `quant.hpp`：4 维特征（均值/标准差/最大值/相邻速度差）对称量化 + int32 点积 + 反量化，阈值 15.0
  - `ota.hpp`：`OtaClient` 状态机 + 版本账本（CRC/签名/兼容性/激活失败回滚/手动回滚）
  - `telemetry.hpp`：`TelemetryQueue`（`device_seq` 入队递增、固定容量缓存、离线不发送、在线按序补传、丢弃计数）
  - `main.cpp`：CLI 与演示剧本

## 验收标准

- [x] `make` 零警告（`-std=c++20 -Wall -Wextra -O2`，Apple clang 17.0.0 实测）
- [x] `make test` 退出码 0，输出 `ph22-project OK`（实测 5 组自测通过：spsc mean=5.50；speed=36.50；score=25.7285 alert=1；ota active=v1.1.0；telemetry sent=2 dropped=2）
- [x] `make demo` 退出码 0：2 段行程（trip#1 里程 0.0525 km / 最高 42.0 / 急加速 2 / DTC=P0301；trip#2 里程 0.0619 km / 最高 48.0 / 急加速 1），告警 13 次；OTA v1.1.0 激活、v1.2.0 回滚、v1.3.0 拒绝后仍 active=v1.1.0；遥测离线 pending=2 → 在线 sent=2 last_seq=2；输出 `ph22-project demo OK`
- [x] 同 ID 错总线、越界编码、OTA 三种拒绝、遥测队列满丢弃均被断言覆盖
- [x] `make clean` 删除 `/tmp/ph22-proj`，仓库无产物

## 验证

```bash
make            # 1. 构建到 /tmp/ph22-proj/edge_runtime
make test       # 2. 模块自测
make demo       # 3. 车端闭环演示
make clean      # 4. 清理
```

## 与 Lattice 车辆主线的对应

- CAN/DBC 层对应 Q1 项目 A 的「帧 → 标准信号」与 Q10 端侧解码；
- 滑窗特征 + INT8 打分对应 Q9/Q10 的端侧实时推理内核（真实项目会把固定权重换成 ONNX Runtime 加载的模型，接口形态不变）；
- OTA 状态机与版本账本对应 `engineering/vehicle-runtime-platform/` 的 E3-1/E3-2 验收（验签→兼容性→激活→失败回退上一可用版本）；
- 遥测队列字段语义对齐 `engineering/vehicle-telematics-platform/q11-q12/telemetry_v1.proto` 的 `UplinkBatch`（`device_seq`、`batch_id`、`clock_quality`、`samples`）。
