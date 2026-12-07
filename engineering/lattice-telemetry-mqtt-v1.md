# Lattice 车端遥测协议 v1.0

本协议用于 TCU 或车辆网关向车企 TSP 上报数据。车端用车型配置解 CAN，按采集策略组织记录，再用 Protobuf 编码并通过 MQTT 发布。TSP 持久保存上报原包，解析成标准记录后交给数据中台。数据中台从行程开始与结束事件生成行程表。

配套定义见 [telemetry_v1.proto](telemetry_v1.proto)。文中的频率、包大小和重试策略是本方案的起始配置。

## 1. MQTT Topic 与载荷

| Topic | 发布方 | Protobuf 消息 | 允许的记录 |
|---|---|---|---|
| `lattice/v1/{tenant_id}/{device_id}/up/telemetry` | TCU | `UplinkBatch` | 整车快照、工况批次、位置、充电过程 |
| `lattice/v1/{tenant_id}/{device_id}/up/events` | TCU | `UplinkBatch` | 车辆事件、报警、DTC、充电开始与结束 |
| `lattice/v1/{tenant_id}/{device_id}/down/ack` | TSP | `IngestAck` | 应用层批次接收结果 |

- 使用 MQTT 5、TLS 和设备证书。Broker 将设备身份绑定到允许的租户和设备 Topic。TCU 只发布自己的 `up` Topic、订阅自己的 ACK；TSP 从受保护的 Topic 和设备档案确定车辆身份。
- 三个 Topic 都用 QoS 1、`retain=false`。Payload 直接写序列化后的字节。MQTT 5 属性可用 `Content Type=application/protobuf` 和 `Payload Format Indicator=0`。二进制消息示例里的十六进制和 Base64 仅用于文档、日志或测试工具展示。
- 本方案的起始限制为每包最多 64 KiB Protobuf Payload、256 条记录，每条工况记录最多 2,048 个样本，同时满足全部限制。TCU 在发送前切包。包大小和记录数仅作为上限。整车快照、位置和工况逐帧触发发送，事件产生即发送，云侧按采样或事件时间处理。
- `v1` Topic 固定为 Protobuf。如果迁移期还保留 JSON，为 JSON 保留独立的旧 Topic 和消费者，避免同一入口猜测编码。

### 在线实时上报与断网补传

- 整车快照每生成一帧、定位模块每产出一个定位点、工况采集范围内每收到一个源帧，TCU 即持久入队并触发 MQTT PUBLISH。工况每个源帧对应一个独立的上报包；同一帧解出的多个信号可放在同一个 `DrivingBatch` 中。跨帧不等下一帧、不等数量阈值，也不等行程结束。源帧由车型通道与解码配置识别。
- 正常联网时连续发布并异步处理 ACK。每个包独立编号，前一包的业务 ACK 只决定该包何时清理。断网时保留各帧的原始时间和原包；恢复连接后，新帧优先、历史队列限速补传并持续推进。TSP 按采样时间更新最新状态并补齐历史。
- 行程进行中，TSP 每收到一帧就可解包转发。实时工况按 `trip_id` 关联，行程开始/结束事件即使迟到，也不阻塞工况的入库和展示；到达结束事件后更新行程汇总。
- 验收时连续输入三个源帧，保持行程开启，逐帧观察 TCU 发包和 TSP 收包。断开网络后再输入一帧，恢复时验证实时新帧和历史补传都能到达，重复投递只产生一份业务记录。分别统计采样到发包、采样到 TSP 持久接收的时延，以及断网积压与补传时长。在线时延目标按实际采样速率、链路与服务容量约定。

## 2. 字段和时间语义

| 字段 | 约定 |
|---|---|
| `schema_minor` | 次版本号，从 0 开始。主版本由 Topic 的 `v1` 决定 |
| `batch_id` | 在同一租户、同一设备内跨重启和两个上报 Topic 唯一。生产设备可生成 UUID，首发前把 Topic、ID 和序列化字节一起写入本地队列 |
| `decode_profile_id` | 该批数据使用的不可变车型解码配置，关联 ECU 软件版本、通道、DBC 与信号映射 |
| `signal_catalog_version` | 工况信号 ID 的定义版本，包含信号含义、类型和单位 |
| `policy_id` | 实际生效的采集策略版本，能追溯样本采集频率、批次配置和触发条件 |
| `base_time_ms`、`clock_quality` | 已同步或估算时，记录 UTC Unix 毫秒基准及质量。无可靠基准时用 `UNSYNCED` 并省略基准，保留同一批次内的相对时间 |
| `record_seq` | 同一批内唯一，从 1 开始。用于记录标识，采样和业务先后由时间决定 |
| `Record.offset_ms` | 相对批次基准的毫秒偏移。工况记录的时间是该组样本的起点 |
| `SignalSample.offset_ms` | 相对工况记录起点的毫秒偏移 |

记录时间 = 批次基准时间 + 记录偏移。工况样本时间还要加上样本自身偏移。TSP 单独记录 `received_at`。无 UTC 基准的记录保留为空的事件时间及其相对偏移，等待时间恢复规则处理；云端接收时间只代表到达时间。车型解码配置、目录、策略或时钟基准发生切换时，车端关闭当前批次，再开新批次。

| 消息 | 业务规则 |
|---|---|
| `VehicleSnapshot` | 车速、READY、SOC 等采用明确字段。只有在采集策略规定的有效窗口内的信号才填入。SOC 用千分值编码，784 表示 78.4% |
| `DrivingBatch` | 每个采样点带信号 ID、样本偏移、质量和可辨别类型的值。未知 ID 单独记录并保留原包。无效值可省略，真实的 0 或 false 使用对应 `oneof` 分支传输 |
| `VehicleEvent` | 行程开始和结束都要有 `Record.trip_id`，同一行程沿用同一个 ID。数据中台按租户、车辆和行程 ID 配对。结束先到时保留等待，齐全后才生成完整行程 |
| `PositionFix` | 坐标采用 WGS 84。有效定位时经纬度均填写，按度乘 10⁷ 表示。无定位时只上报状态；经纬度的零值是合法坐标 |
| `AlarmTransition` / `DtcStatus` | 报警出现与解除沿用同一个报警 ID。DTC 保留 ECU、编码体系与故障码，状态位按编码体系解释 |
| `ChargeRecord` | 同一会话共用 `charge_session_id`。开始、过程、结束用独立消息体。示例约定电池电流正为放电、负为充电，结束电量用电池侧 Wh |

## 3. 持久接收、重传和去重

1. TSP 校验身份、Topic、负载大小和批次头，以 `tenant_id + device_id + batch_id` 作为原包幂等键，持久保存首份原始字节和来源元数据。MQTT 的 PUBACK 只确认协议接收。TSP 在原包持久写入后，另发业务 ACK。
2. 同一批次重发相同 Topic 和字节，TSP 返回 `STORED`。同一批次 ID 对应不同的 Topic 或内容时返回 `ID_CONFLICT`，保留首份数据并记录冲突。能够识别批次 ID 的永久批次级校验失败可以返回 `REJECTED`。无法识别 ID 的异常包走诊断流，设备发送队列设重试上限，避免无止境重发。
3. TCU 收到 `STORED` 后清理相应队列条目。ACK 超时时按退避策略重发持久保存的同一份 Payload。永久拒绝或 ID 冲突转到设备诊断队列供排查。
4. TSP 从持久接收记录异步解析。可识别的有效记录转发，未知消息体和单条校验失败记录进入异常流。业务 ACK 表示原包已经持久接收，数据中台入库进度单独监控。
5. 数据中台按批次身份和 `record_seq` 幂等写入，工况展开时再带原始样本序号。补传、消息重发和解析重放使用同一份身份键。重放修复可以按键更新受影响的派生记录。

## 4. 版本兼容与部署顺序

| 变化 | 做法 |
|---|---|
| 添加可忽略的新字段 | 保持 v1 Topic，使用新字段号并提升 `schema_minor`。标量数值和布尔值在需要区分缺失和零值时用 `optional` |
| 添加枚举值或新的 `oneof` 消息体 | 使用新编号。旧解析器继续处理已识别字段，把无法识别的类型标记并留存原包。先升级 TSP，再向设备打开新类型 |
| 移除已发布字段 | 保留其编号和名称为 `reserved`。历史原包按仍受支持的旧解析器回放 |
| 修改已有字段的单位、类型、业务含义或必填语义 | 用新字段迁移并经历并存期，或发布新主版本 Topic（例如 `v2`）。为旧设备和离线队列保留有明确期限的旧入口 |
| OTA 改了车型信号映射 | 只更新 `decode_profile_id`，旧批次仍带采集时的配置和目录版本 |
| 标准信号的业务含义或单位变化 | 目录分配新信号 ID。消费者按目录版本解析并保留数据来源 |

兼容测试至少覆盖旧车到新 TSP、新车到旧 TSP、未知 `oneof`、零值和缺失值、批次重发，以及旧配置批次在车辆升级后补传。涉及旧解析器不认识的新语义时，由设备发布策略控制启用范围。

## 5. 可复现的示例 Payload

发布 Topic 为 `lattice/v1/demo/tcu-017/up/telemetry`。下面是供 `protoc` 读取的 TextProto。运行时传输的是下一块里的原始字节。

```textproto
batch_id: "b-042"
base_time_ms: 1796601600000
decode_profile_id: "a-vcu1-r3"
signal_catalog_version: 3
records {
  record_seq: 1
  offset_ms: 2000
  trip_id: "T-081"
  vehicle_snapshot {
    speed_kmh: 42.0
    ready: true
    soc_tenths_pct: 784
  }
}
policy_id: "q1-baseline"
clock_quality: CLOCK_QUALITY_SYNCED
```

示例二进制共 **68 字节**，`schema_minor` 省略时读为 0。

```text
12 05 62 2D 30 34 32 18 80 B0 B3 EE A4 34 22 09
61 2D 76 63 75 31 2D 72 33 28 03 32 18 08 01 10
D0 0F 1A 05 54 2D 30 38 31 52 0A 0D 00 00 28 42
10 01 18 90 06 3A 0B 71 31 2D 62 61 73 65 6C 69
6E 65 40 01
```

同一份字节的 Base64：

```text
EgViLTA0MhiAsLPupDQiCWEtdmN1MS1yMygDMhgIARDQDxoFVC0wODFSCg0AAChCEAEYkAY6C3ExLWJhc2VsaW5lQAE=
```

TSP 解出北京时间 **2026-12-07 08:00:02** 的整车快照，车速 **42 km/h**、READY **开启**、SOC **78.4%**。设备与车辆的对应关系由 TSP 档案查询。若设备重发此包，业务记录仍只有一条。

将上述 TextProto 另存为 `example.textproto` 后，可使用支持 proto3 optional 的 `protoc` 复现：

```bash
protoc -I . --encode=lattice.telemetry.v1.UplinkBatch telemetry_v1.proto < example.textproto > payload.bin
protoc -I . --decode=lattice.telemetry.v1.UplinkBatch telemetry_v1.proto < payload.bin
```

## 参考规范

- [OASIS MQTT 5.0](https://docs.oasis-open.org/mqtt/mqtt/v5.0/mqtt-v5.0.html)
- [Protocol Buffers proto3 Language Guide](https://protobuf.dev/programming-guides/proto3/)
