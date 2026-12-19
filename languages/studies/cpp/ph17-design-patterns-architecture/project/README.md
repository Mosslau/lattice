# ph17 阶段项目：车载信号解码管线接口设计 demo

> 对应 roadmap ph17「推荐项目」的接口/分层 demo（`ISignalDecoder` → `IPipelineStage` → `SignalRuntime`）。**边界声明：本项目是「接口 + 分层 + 依赖注入」的模块组织 demo，不是完整车端运行时**——真实 CAN/DBC 编解码、OTA 状态机、INT8 推理封装属 [ph22 嵌入式、车载与端侧 AI 工程阶段](../../ph22-embedded-automotive-ai/22-embedded-automotive-ai.md)的内容；本项目只演示一件事：**中大型模块怎么靠接口、分层、工厂与依赖注入组织起来**（roadmap 阶段目标「用恰当抽象组织中大型 C++ 项目」）。

## 需求

实现 `edgedemo` 命令行 demo，跑通「CAN 帧 → 解码 → 处理管线 → 告警观察者」链路：

- **信号层 `signal.h/cpp`**：`Frame`（bus/id/8 字节）、`Signal`（name/value）、解码策略接口 `ISignalDecoder` 与两个实现 `SpeedDecoder`（bus0/0x0B4 大端 16 位 factor 0.01）、`IgnitionDecoder`（bus0/0x1A0 1 位）
- **管线层 `pipeline.h/cpp`**：阶段接口 `IPipelineStage`（`RangeFilterStage`、`ThresholdAlertStage`）；告警观察者接口 `IAlertObserver` + `AlertCounter`；`Pipeline` 组合多个阶段
- **组合根 `runtime.h/cpp`**：`DecoderRegistry`（解码器注册表）与 `SignalRuntime`（注入解码器表与管线，统一处理帧）
- **`main.cpp`**：自测断言 + 演示输出（36.5 km/h 正常、95 km/h 触发告警、点火帧、未知帧失败）

## 功能清单

- [x] `signal.h/cpp`：帧模型、Motorola 大端位提取、两个解码策略
- [x] `pipeline.h/cpp`：阶段接口与两个实现、观察者告警计数、管线组合
- [x] `runtime.h/cpp`：注册表、依赖注入组合根、错误路径
- [x] `main.cpp`：断言与演示输出
- [x] `Makefile`：`make` / `make run` / `make test` / `make clean`

## 验收标准

- [x] `make` 零警告（`-std=c++17 -Wall -Wextra`，Apple clang 实测）
- [x] `make test` 退出码 0，输出 `ph17 edgedemo OK (alerts=1 last=overspeed (95.000000))`
- [x] 覆盖正常解码、超阈值告警、未知帧错误路径与管线描述
- [x] `make clean` 清理 `/tmp/ph17-proj`，仓库零残留
