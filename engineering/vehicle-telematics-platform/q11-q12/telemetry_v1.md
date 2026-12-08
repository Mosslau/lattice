# 车端遥测协议与数据链路设计 v1

> 车端按解码配置取信号、按采集策略组包，Protobuf + MQTT 上报；TSP 先持久原包再异步解析，数据中台按批次幂等入湖。
> [telemetry_v1.proto](telemetry_v1.proto) ｜ 落地 [TSP](../README.md)、[数据中台](../../vehicle-data-platform/README.md) ｜ v1 · `schema_minor = 1` ｜ 设计冻结 · 实施 Q11–Q12

文中频率、包大小与退避为起始配置，按车型实测调整。§1–§15 为数据面，§16–§21 为配套工件与控制面。

## 1. 范围

| 维度 | 本文定义 | 另行定义 |
|---|---|---|
| 数据面 | 上行遥测与事件、下行业务回执 | — |
| 控制面 | 配置下发、签名清单、激活回报与回滚（§16–§20） | — |
| 诊断 | — | 异常包与故障片段通道 |

`TelemetryRef` 是端侧运行指标与推理结果，本文的 `UplinkBatch` 是车辆业务信号；两者共用设备证书与接入层，按 Topic 分流，互不替代。ph01 单租户，`tenant_id` 取部署固定值（示例 `demo`）。

## 2. 责任边界

| 单元 | 负责 | 不负责 |
|---|---|---|
| 车端网关（TCU） | DBC 解码、单位与枚举标准化、逐帧发送与断网缓存、配置兼容性 | 行程汇总、跨车聚合 |
| TSP 接入 | 鉴权、Topic 与大小校验、原包持久化、业务 ACK | 落湖、特征、训练 |
| TSP 解析 | 解包成标准记录、关联车辆、异常记录关联原包 | 行程与窗口聚合 |
| 数据中台 | 幂等入明细、对齐去重、行程/充电/告警汇总、信号目录、数据集与特征 | 训练与制包 |
| 算法中台 | 训练、评估、模型登记与审批 | 车端执行、配置下发 |

生产链路上解码只有一处：车端。TSP 不重算物理量；修正云端解析可重放原包，纠正错误 DBC 必须依赖专项采集的原始 CAN 片段，用采集编号关联告警。

## 3. 数据流

```mermaid
flowchart TD
    A["车内数据源（CAN、ECU、GNSS）"] --> B["车端网关（解码、标准化、逐帧发送、缓存）"]
    B -->|"Protobuf / MQTT"| C["TSP 接入（认证、校验、持久接收）"]
    C --> E["持久接收日志（原始上报包）"]
    E -->|"实时消费或按范围重放"| D["TSP 解析（协议解包、输出标准记录）"]
    D --> F["数据中台（去重、时序对齐、行程关联）"]
    F --> G["实时工况与车辆状态"]
    F --> H["湖中明细、特征与数据集快照"]
    H --> I["算法训练、评估与模型登记"]
```

TSP 持久写入成功后才由解析器消费，实时与重放读同一份原包，避免实时已转发、归档却失败。

## 4. 采集与触发

**实时约定：** 在线时每个工况源帧即触发独立上报，同帧多信号可同包；快照每帧、定位每点即时上报。行程未结束即可查询与入库，结束事件只做收尾汇总。

| 业务数据 | 车端触发与打包 | 云端使用 |
|---|---|---|
| 整车快照 | 每帧即发；按有效窗口取值，缺失与真实零值分别表达 | 车队看板、车辆状态 |
| 行驶工况 | 每个纳入采集的源帧一包，同帧多信号各有 ID，连续帧独立发送 | 实时曲线、驾驶行为、能耗特征 |
| 位置 | 每个定位点即发，携带时间、坐标系与有效性 | 轨迹、道路场景关联 |
| 报警与 DTC | 告警与解除沿用同一 ID；DTC 单独上报，按需关联故障片段 | 告警时长、诊断历史 |
| 充电 | 开始与结束发事件，过程按策略采样，共用充电会话 ID | 充电曲线、时长、电量 |
| 车辆事件 | READY 变化后发行程开始/结束，携带同一行程 ID 与里程、SOC、原因 | 生成行程；运行中工况按行程 ID 先入库 |

## 5. 上报、补传与缺口

- 入队即持久（Topic、`batch_id`、`device_seq`、字节、采样时间）；收到 `STORED` 才清理，`REJECTED` 与 `ID_CONFLICT` 转诊断队列。
- 断网保留原字节与采样时间；恢复后新帧优先、历史限速补传，`device_seq` 不重编。
- 队列容量 ≥ `峰值帧率 × 断网时长 × 单包字节 × 1.3`；100 帧/s、8 h、120 B 约需 450 MB。
- 缺口对账：`(末 seq − 首 seq + 1) − 收到批次数 − Σ dropped_batches` 为未解释缺口，大于 0 告警；积压看 `queued_batches`。

## 6. Topic 与会话

| Topic | 发布方 | 消息 | 允许的记录 |
|---|---|---|---|
| `lattice/v1/{tenant_id}/{device_id}/up/telemetry` | TCU | `UplinkBatch` | 快照、工况、位置、充电过程（`stage = sample`） |
| `lattice/v1/{tenant_id}/{device_id}/up/events` | TCU | `UplinkBatch` | 事件、报警、DTC、充电开始与结束 |
| `lattice/v1/{tenant_id}/{device_id}/down/ack` | TSP | `IngestAck` | 批次接收结果 |

1. MQTT 5 + TLS + 设备证书；ACL 限制设备只发布自己的 `up/*`、订阅自己的 `down/ack`，身份以设备和 Topic 为准。
2. QoS 1、`retain=false`、`Payload Format Indicator=0`。
3. `Clean Start=1`、`Session Expiry=0`：设备本地队列是唯一真源，避免 broker 重投与设备补传形成两套重试源。
4. 单设备预算 ≤ 200 msg/s、≤ 1 MiB/s、单包 ≤ 64 KiB；超预算时降采样，不靠 broker 排队吸收。
5. `v1` 固定 Protobuf；若保留 JSON，另开旧 Topic 与独立消费者。

## 7. 字段与时间

| 字段 | 约定 |
|---|---|
| `schema_minor` | 0 初版；1 增加 seq/积压字段、`NOT_COLLECTED` 与事件/ACK 可选字段 |
| `batch_id` | 租户 + 设备内唯一，跨重启与两个 Topic 唯一；UUIDv4 或“设备号-启动次数-序号”；≤ 64 字符 |
| `device_seq` | 设备级单调序号，入队 +1，持久化 |
| `dropped_batches` / `queued_batches` | 见 §5 |
| `decode_profile_id` | 不可变解码配置：车型、硬件、ECU 软件、通道、DBC 摘要 |
| `signal_catalog_version` | 工况信号 ID 的定义版本 |
| `policy_id` | 实际生效的采集策略 |
| `base_time_ms` / `clock_quality` | UTC 毫秒基准与质量；无可靠基准用 `UNSYNCED` 并省略 |
| `record_seq` | 批内唯一，从 1 开始 |
| `Record.offset_ms` | 相对批次基准；工况记录为该组样本起点 |
| `SignalSample.offset_ms` | 相对工况记录起点 |

- 记录时间 = 基准 + 记录偏移；样本时间再加样本偏移。
- `UNSYNCED` 时业务时间留空，`received_at` 只作到达时间，不得反推；跨批顺序由 `device_seq` 与采样时间共同决定。
- 时钟、配置、目录或策略切换时关闭当前批次。
- 样本序号 = `samples` 数组下标，0 基，写入时冻结。

## 8. 校验

| Topic | 允许的 `Record.body` |
|---|---|
| `up/telemetry` | `vehicle_snapshot`、`driving_batch`、`position_fix`、`charge`（`sample`） |
| `up/events` | `vehicle_event`、`alarm`、`dtc`、`charge`（`started` / `ended`） |

| 上限 | 值 | 超限处理 |
|---|---|---|
| Payload | 64 KiB | 按记录边界切包，单记录不跨包 |
| 批次记录数 | 256 | 切包 |
| 单条工况样本 | 2,048（实测 40,196 B） | 切分到多批 |
| `batch_id`、`*_id` | 64 字符 | 批次拒收 |
| `dtc_code` | 32 字符 | 记录异常 |
| `detail` | 256 字符 | 截断 |

三个上限需同时满足，有效上限是字节：256 × 2,048 约 10 MB，不可能同包。

批次级失败整包 `REJECTED`；记录级异常（Topic 不匹配、未知 `oneof`、越界）只转异常流，批次仍可 `STORED`。`CLOCK_QUALITY_UNSPECIFIED` 按 `UNSYNCED` 处理，`SAMPLE_QUALITY_UNSPECIFIED` 批次拒收。

单位：SOC 用 `*_tenths_pct`（0..1000 即 0..100.0%），坐标 WGS 84 度 × 1e7，电流正放负充，能量 Wh，时间 UTC 毫秒。

未知 `signal_id` 按 §21 处理。

## 9. 去重与 ACK

| 层级 | 幂等键 |
|---|---|
| 原包 | `tenant_id + device_id + batch_id` |
| 记录 | 上一行 + `record_seq` |
| 工况样本 | 上一行 + 样本序号（0 基） |

TSP 顺序：校验 → 持久写原包 → 发 `IngestAck` → 异步解析；PUBACK 只代表协议接收。

| `status` | 含义 | 设备动作 |
|---|---|---|
| `STORED` | 已持久化，重复字节同样回 `STORED` | 清理该队列项 |
| `ID_CONFLICT` | 同 ID 不同 Topic 或字节 | 保留首份，转诊断，不再重发此 ID |
| `REJECTED` | 批次级失败 | 超限切包重发；不支持则升级或停发；参数错转诊断 |

超时 5 s，退避 1/2/4/8/16/32/60 s，最多 10 次后转诊断。重放沿用同一身份键，按 `record_seq` 覆盖派生记录。

## 10. 版本兼容

| 变化 | 做法 |
|---|---|
| 新增可忽略字段 | 保持 v1，新字段号并升 `schema_minor`；区分缺失与零值用 `optional` |
| 新增枚举或 `oneof` | 用新编号；先升 TSP，再向设备打开 |
| 删除字段 | 写 `reserved`，历史原包按旧解析器回放 |
| 改单位、类型或语义 | 新字段并存期，或新主版本 Topic（`v2`） |
| OTA 改信号映射 | 只改 `decode_profile_id`，旧批次保留采集时版本 |
| 信号含义变化 | 目录分配新 ID |

v1.1 增量均可选（缺省等同 v1.0）：`device_seq`、`dropped_batches`、`queued_batches`、`SAMPLE_QUALITY_NOT_COLLECTED`、`VehicleEvent` 里程/SOC/原因、`IngestAck` 原因/文本/写入时间/次版本。

部署顺序：先升级云侧，再放开设备；旧解析器忽略未知字段并保留原包。

## 11. 示例：一帧车速的完整旅程

以 EV-017 为例：北京时间 08:00:02，设备 tcu-017，动力 CAN 帧 `0x123 / 68 10 00 00 01 00 00 00`。

| 步骤 | 结果 |
|---|---|
| ① 解码 | 配置 `a-vcu1-r3` 约定前两字节小端、比例 0.01；`0x1068 = 4200` → 42.00 km/h。同一帧第 5 字节还解出 READY，该值随快照包上报（§4） |
| ② 上报 | 批次 `b-042`（设备序号 18342）、记录 1、行程 `T-081`、目录版本 3；目录中 101 表示车速，样本记为 `101 / 42.0 / VALID` |
| ③ 接收 | 原样保存 Topic、字节与接收时间，返回 `STORED`；异步解析出设备、车辆、采样时间、信号值、质量与原包引用 |
| ④ 入湖 | 样本立即进入行程 T-081 曲线；明细保留采样时间、到达时间、源版本、记录序号与样本序号，可追溯到 `b-042` |
| ⑤ 特征 | 与同车同行程其他有效样本共同参与窗口特征；先检查覆盖率与时钟质量，再决定能否入训练 |

同一时刻的线上字节，Topic `lattice/v1/demo/tcu-017/up/telemetry`，共 **83 字节**；`schema_minor` 省略按 0 读。

```textproto
schema_minor: 1
batch_id: "b-042"
base_time_ms: 1796601600000
decode_profile_id: "a-vcu1-r3"
signal_catalog_version: 3
records {
  record_seq: 1
  offset_ms: 2000
  trip_id: "T-081"
  driving_batch {
    samples {
      signal_id: 101
      offset_ms: 0
      quality: SAMPLE_QUALITY_VALID
      float_value: 42.0
    }
  }
}
policy_id: "q1-baseline"
clock_quality: CLOCK_QUALITY_SYNCED
device_seq: 18342
dropped_batches: 0
queued_batches: 2
```

```text
08 01 12 05 62 2D 30 34 32 18 80 B0 B3 EE A4 34
22 09 61 2D 76 63 75 31 2D 72 33 28 03 32 1D 08
01 10 D0 0F 1A 05 54 2D 30 38 31 5A 0F 0A 0D 08
65 18 01 21 00 00 00 00 00 00 45 40 3A 0B 71 31
2D 62 61 73 65 6C 69 6E 65 40 01 48 A6 8F 01 50
00 58 02
```

Base64：

```text
CAESBWItMDQyGICws+6kNCIJYS12Y3UxLXIzKAMyHQgBENAPGgVULTA4MVoPCg0IZRgBIQAAAAAAAEVAOgtxMS1iYXNlbGluZUABSKaPAVAAWAI=
```

TSP 解出北京时间 2026-12-07 08:00:02 的工况样本：信号 101 = 42.0 km/h、质量 VALID，行程 T-081；这是该设备第 18342 个包，发送时队列还有 2 包待确认。重发同字节只产生一条业务记录。

回执示例（`down/ack`，18 字节）：

```textproto
batch_id: "b-042"
status: INGEST_STATUS_STORED
stored_at_ms: 1796601602345
schema_minor: 1
```

将上面的 TextProto 存为 `example.textproto` 后可复现：

```bash
protoc -I . --encode=lattice.telemetry.v1.UplinkBatch telemetry_v1.proto < example.textproto > payload.bin
protoc -I . --decode=lattice.telemetry.v1.UplinkBatch telemetry_v1.proto < payload.bin
```

## 12. 配置发布

```mermaid
flowchart TD
    A["车辆档案（车型、硬件、ECU 软件清单）"] --> C["匹配目标车辆"]
    B["配置仓库（DBC、信号映射、采集策略）"] --> V["回放校验与版本发布"]
    V --> C
    C --> D["TSP 分批下发目标版本"]
    D --> E["TCU 校验兼容性与完整性"]
    E -->|"通过"| F["原子切换配置并上报实际版本"]
    E -->|"失败"| G["上报失败原因与当前版本"]
    F --> H["版本账本与质量监控"]
    G --> H
    H -->|"暂停或回退"| D
```

分工：数据中台维护信号目录，车型负责人维护 DBC 与映射，TSP 持有车辆档案与账本，TCU 对兼容性负责。数据面不承载配置；配置面见 §20，其依赖的目录、解码配置与签名清单见 §16–§18。

| 版本 | 回答的问题 | 示例 |
|---|---|---|
| `decode_profile_id` | 这款车、这套硬件与 ECU 软件用哪路总线、哪份 DBC、哪种比例？ | VCU 1.x 取前两字节，2.x 取第 3–4 字节；`A4 01` 小端得 420，×0.1 仍为 42.0 km/h |
| `signal_catalog_version` | 标准信号 ID 在这一版表示什么？ | 101 表示实际车速；仪表车速另分配 ID，历史版本保留 |
| `policy_id` | 采哪些源帧、如何生成快照、何时专项采集？ | 新策略纳入电池工况帧，该帧一到即发 |
| 主版本与 `schema_minor` | TSP 如何解释上传包？ | 兼容变更用新字段号升 minor；破坏性变更走新主版本 |

**发布清单。** 绑定车型、硬件料号、ECU 软件版本集合、通道拓扑、DBC 摘要与签名；先回放旧版与新版原帧验证单位、边界与质量，再灰度到匹配车辆；设备在帧边界切换，并把实际配置写入后续每个包，TSP 记录目标版本、实际版本、生效时间与结果。

**失败处理。** 仅当旧配置仍适配当前硬件与 ECU 软件才沿用；无匹配或冲突则隔离受影响信号并记录版本，其余来源继续。回滚同样校验兼容性；离线期间的包按采集时版本处理。

## 13. 从原包到训练样本

| 数据层 | 产物 | 关键处理 |
|---|---|---|
| 接入原始层 | 原包归档、接收元数据、异常记录 | 按接收日期归档，支持重放定位 |
| 标准明细层 | `driving_samples`、`vehicle_snapshots`、`position_fixes`、报警/DTC、充电与事件 | 幂等展开、质量校验，区分有效零值/无效/过期/未采集 |
| 业务汇总层 | `trips`、充电会话、告警区间、窗口特征 | 按车辆与实例 ID 关联；事件乱序时先存边界，补齐后更新 |
| 训练数据层 | `DatasetRef`、`FeatureRef`、不可变快照 | 登记来源分区、版本、过滤、标签与划分；迟到修正产生新快照 |

本地第一版用 Parquet 存明细、DuckDB 算行程与特征；后续迁对象存储并按快照发布训练集，实时与批量共用同一套单位、窗口与质量规则。

**算法例子：** 以行程内 t 为锚点，输入只取 t 前可用信号——时间加权的平均车速、停车占比与电压电流特征，长缺口按特征版本规则剔除；标签为 t 后 60 s 的电池净输出能量（∫UI dt ÷ 3600，放电为正）。按车辆与时间划分并清除重叠窗口，基线为历史平均功率，按车型、硬件与解码配置分组评估；登记 `ModelRef` 时关联快照、特征、代码与报告。

## 14. 验收

| 场景 | 通过条件 | 段 |
|---|---|---|
| 行程中连续三个工况帧 | 结束事件未到时逐帧可见三次发布与三次持久接收，实时曲线可查；记录两段时延 | S0-1、V1-5 |
| 两车型、两路 CAN 同 ID | 按车辆配置与通道选对 DBC，两套动力帧都解出 42.0 km/h；车身 CAN 同 ID 不进动力车速 | V1-1 |
| 断网、升级、补传、重复投递 | 升级前原包仍带旧配置；恢复后新帧先到、旧包补齐；重复投递只留一份 | S0-3、V1-2 |
| 缺口可计量 | 人为丢弃 N 包后 `device_seq` 与 `dropped_batches` 对账为 0；静默丢一包则缺口计 1 并告警 | S0-1、V1-2 |
| 行程事件乱序、时钟失同步 | 结束先到仍可配对；失同步样本标记质量并保留相对时间，过滤可复现 | V1-4、V1-5 |
| 修正规则后重放与训练 | 从原包重放到快照，同版本得到相同行数、行程与特征；模型可追到样本、原包与解码配置 | V1-2、V2-1、V3-2 |

## 15. 未决与相邻文档

1. **控制面落地**：消息与状态机见 §20，仍待固化为 `config_v1.proto` 并进 C1；在此之前 `decode_profile_id` 随 OTA 包携带。
2. **诊断通道**：无法识别身份的异常包、`capture_id` 指向的故障片段。
3. **契约**：`DecodeProfileRef`、`SignalCatalogRef`、`CollectionPolicyRef` 需进入 C1（8 → 11 项）；`TelemetryRef` 与 `UplinkBatch` 并列还是合并待定。
4. **口径统一**：平台工程车云链路、TSP §1、数据中台 §1/§7 需改为“车端解码、TSP 解析、中台对齐”；V1-1 改为“接标准记录，DBC 回放留作故障专项”。
5. **夹具**：42.0 km/h 的 CAN 帧、DBC、目录样例与原包 fixture 尚未落盘，建议放 `engineering/fixtures/` 并用 `make` 跑重放比对。


## 16. 信号目录

目录是信号 ID 的唯一事实源：一个 ID 对应一个含义、单位、类型与范围，解析、建表、校验都引用它。文件按版本发布，`signal_catalog_version` 与文件摘要一起进配置清单。

```json
{
  "version": 3,
  "released_at": "2026-11-30",
  "signals": [
    { "signal_id": 101, "name": "vehicle_speed", "label": "实际车速",
      "unit": "km/h", "type": "double", "range": [0, 300],
      "rate_hz": 10, "owner": "ee-power", "status": "active" },
    { "signal_id": 102, "name": "displayed_speed", "label": "仪表显示车速",
      "unit": "km/h", "type": "double", "range": [0, 300],
      "rate_hz": 1, "owner": "ee-body", "status": "active" }
  ]
}
```

- ID 全局唯一、永不复用；含义或单位变化分配新 ID，旧 ID 标 `deprecated` 并给 `sunset_at`。
- 编号分块（如 1xx 动力、2xx 电池、3xx 车身）写进目录规范；单位走 SI 白名单；枚举必须给取值表。
- 每条记录带 owner 与 status；废弃信号不得被新配置引用。
- 校验覆盖唯一性、分块、单位、范围与废弃引用五项，脚本在 CI 跑。

验收：目录 v3 通过校验；重复 ID、越界单位、废弃引用各被拒绝。

## 17. 解码配置

解码配置把 DBC 信号绑定到目录 ID，并给出换算规则。它按车型、硬件、ECU 软件版本发布，内容哈希即 `decode_profile_id`。

```yaml
profile_id: a-vcu1-r3
applies_to:
  model: "A"
  hardware: ["Rev.C"]
  ecu: { "VCU": ">=1.3.0 <2.0.0" }
source:
  dbc: powertrain_v3.dbc
  dbc_sha256: "…"
frames:
  - bus: powertrain_can
    can_id: 0x123
    signals:
      - dbc_signal: VehSpd
        target_signal_id: 101
        bytes: [0, 1]
        endian: little
        factor: 0.01
        offset: 0
        invalid_raw: 0xFFFF
```

- `target_signal_id` 必须存在于目录且为 `active`，否则配置不能发布。
- `factor`/`offset` 用样本帧回放验证：`68 10` 必须得到 42.0 km/h。
- `applies_to` 的 ECU 版本区间必须能与车辆档案匹配（§19）。
- 修改任一字段都产生新 profile，不复用旧 ID。

验收：配置通过校验并在样本帧上回放正确；引用不存在或已废弃信号时发布失败。

## 18. 签名清单

清单说明一次下发包含什么、发给谁、谁批准的，并整体签名。车端验签通过才激活；TSP 账本记录目标清单与实际激活版本。

```json
{
  "manifest_version": 1,
  "package_id": "cfg-20261130-01",
  "targets": { "model": "A", "hardware": ["Rev.C"], "ecu": { "VCU": ">=1.3.0 <2.0.0" } },
  "artifacts": [
    { "type": "catalog", "id": "signal_catalog", "version": 3, "sha256": "…" },
    { "type": "profile", "id": "a-vcu1-r3", "sha256": "…" },
    { "type": "policy",  "id": "q1-baseline", "sha256": "…" }
  ],
  "compatibility": { "schema_minor_min": 1, "tcu_min": "2.4.0" },
  "rollout": { "batch": 1, "canary_pct": 5, "rollback_to": "a-vcu1-r2" },
  "approvals": [{ "role": "sys-admin", "who": "…", "at": "…" }],
  "signature": { "alg": "Ed25519", "key_id": "cfg-key-01", "value": "…" }
}
```

- 签名覆盖整个清单（含 artifacts 的哈希），任一文件被改都会验签失败。
- 审批缺失、清单过期、兼容性不符时拒装并回滚。
- 私钥在 HSM；车端预置公钥，按 `key_id` 轮换。

验收：清单签发→车端验签→激活；篡改任一哈希或删除审批后验签失败。

## 19. 车辆档案与 ECU 清单

档案从“车型 + 硬件 + 设备”扩到每块 ECU 的软硬件版本，配置匹配才有依据。

```json
{
  "vin": "…EV017…",
  "device_id": "tcu-017",
  "model": "A",
  "hardware": "Rev.C",
  "ecus": [
    { "ecu_id": "VCU", "part_number": "…", "sw_version": "1.3.2",
      "hw_version": "Rev.C", "source": "下线写入", "updated_at": "…" }
  ]
}
```

- 三个来源：下线制造写入、OTA 回报、诊断读取（UDS 服务）。
- 匹配规则：清单要求 ⊆ 档案 ECU 集合且版本落在区间内；不匹配则不下发、记冲突。
- 档案变更留历史（谁改、何时、来源），账本按车辆记录。

验收：查 VIN 可列出 ECU 清单；给定清单能算出匹配/不匹配与原因。

## 20. 控制面

配置下发走独立 Topic，与数据面分开。

| Topic | 发布方 | 消息 |
|---|---|---|
| `lattice/v1/{tenant_id}/{device_id}/down/config` | TSP | `ConfigTask`、`ConfigRollback` |
| `lattice/v1/{tenant_id}/{device_id}/up/config-ack` | TCU | `ConfigAck`、`ConfigState` |

| 消息 | 方向 | 关键字段 |
|---|---|---|
| `ConfigTask` | 云→车 | `task_id`、清单引用与下载地址、截止时间、`rollback_to` |
| `ConfigAck` | 车→云 | `task_id`、状态（downloaded/verified/activated/failed）、原因、实际版本 |
| `ConfigState` | 车→云 | 当前 catalog/profile/policy 版本、生效时间（变化或心跳上报） |
| `ConfigRollback` | 云→车 | `task_id`、目标版本 |

- 状态机：`pending → downloaded → verified → activated`；失败进 `failed`，激活后可 `rolled_back`。
- 账本只认 `activated`：目标清单、实际 profile/catalog/policy、生效时间、操作人。
- 失败处理：验签失败、兼容性不符、下载超时都回报并保留旧配置；重复任务按 `task_id` 幂等。
- 消息体待固化为独立 `config_v1.proto`，并纳入 C1 契约。

验收：下发任务→车端激活→账本可查实际版本；制造一次版本不兼容并完成回滚演练。

## 21. 未知 signal_id

解析时用批次自带的 `signal_catalog_version` 查目录。查不到的样本按记录级异常处理，不拒整包：

1. 该样本进异常流，记录 `tenant/device/batch_id/record_seq/sample_idx/signal_id/catalog_version/received_at`，并保留原包引用。
2. 同批其他样本照常入库，批次状态仍为 `STORED`。
3. `catalog_version` 高于 TSP 支持版本时整包 `REJECTED`，原因 `UNSUPPORTED_SCHEMA`——整包都无法解释。
4. 设备侧在配置激活时校验所有 `target_signal_id` 存在于目录，避免带病发包。
5. 未知 ID 比例按 `device_id + signal_id + catalog_version` 聚合并告警。

验收：构造含 999 的批次，异常流有记录、其余样本入库、批次仍为 `STORED`。

**参考**：[OASIS MQTT 5.0](https://docs.oasis-open.org/mqtt/mqtt/v5.0/mqtt-v5.0.html) ｜ [Protocol Buffers proto3](https://protobuf.dev/programming-guides/proto3/)
