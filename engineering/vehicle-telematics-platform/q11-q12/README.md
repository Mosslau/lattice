# Q11–Q12 遥测设计（TSP）

本目录是车联网中台在 Q11–Q12 实施的遥测协议与数据链路设计：Q11 对应 S0（接入与版本契约），Q12 对应 S1（车队编排与联调）。

- [telemetry_v1.md](telemetry_v1.md)：数据面 Topic、字段、校验、去重与 ACK、版本兼容、配置发布、信号目录与验收
- [telemetry_v1.proto](telemetry_v1.proto)：`lattice.telemetry.v1` 报文集

设计已冻结，实施与验收见[车联网中台 README](../README.md) 的 S0–S1；Q1–Q10 不落实现代码。
