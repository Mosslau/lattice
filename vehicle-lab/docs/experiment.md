# 实验记录模板

[实验室首页](../README.md) · [季度项目](roadmap.md)

复制到对应实验目录，按“日期-项目-场次”命名。未测项标为待测，保留失败记录。

| 项目 | 填写内容 |
|---|---|
| 标识 | 日期、季度、实验编号、目的、预先约定的通过标准 |
| 来源 | 实体 / 仿真 / 公开数据，来源、许可、日志位置与校验值 |
| 版本 | 小车版本、硬件清单、固件提交、模型版本、配置 |
| 条件 | 场地、轮径、每圈计数、载重、电量、传感器标定与采样周期 |
| 操作 | 初始状态、操作顺序、停止条件、复现命令 |
| 质量 | 时间基准、单位、缺失、重复、异常与处理方法 |
| 结论 | 通过 / 未通过 / 待测，局限、改动与复测安排 |

## 轮速实验示例表

| 场次 | 卷尺距离 m | 左轮 m | 右轮 m | 平均 m | 绝对误差 m | 相对误差 % | 缺帧数 |
|---|---:|---:|---:|---:|---:|---:|---:|
| 1 | | | | | | | |
| 2 | | | | | | | |
| 3 | | | | | | | |

相对误差为绝对误差除以正的卷尺距离再乘 100%。静止时只报告漂移量。附急停、超时停驱与恢复通信后的状态记录。

## V1.0 R3 · 行程归档

每次上电独立 run_id，在 runs/日期-车辆-场次/ 归档。原始文件只读，清洗和注入故障使用副本。合成、实物和公开数据分开。禁止保存配对凭据。

| 文件 | 必填信息 |
|---|---|
| manifest.json | run_id、来源、板卡、固件提交、协议、实装 BOM、载荷、左右轮米/计数、S01 与 S02 校准版本、场景、文件校验值 |
| raw.csv | UTF-8 逗号分隔，20Hz。最小列 session,seq,t_ms,left_count,right_count,voltage_v,current_a。序号递增，单调毫秒，左右累计计数已展开回绕，前进为正，放电为正 |
| events.csv | session、token、签发与接收时间、PC10、STBY、OE、联锁、故障、复位和测试编号。300ms 验收另附台架波形 |
| report.json | 正常段里程、位移、能耗、有效秒数和质量计数。另附 T09 卷尺对照、T21 在线累计对照 |

实车另记 run_id、source、token、target_mps、steer_cmd_deg、steer_meas_deg、angle_valid、left_target_rpm、right_target_rpm、left_rpm、right_rpm、left_pwm_pct、right_pwm_pct、servo_us、vm_v、vs_v、power_w、energy_wh、distance_m、state、fault_code。角度失效留空并标无效，禁止以指令填充。

在 vehicle-lab 下运行[回放](../testing/replay.py)，示例参数用左右实测米/计数替换。

~~~bash
python3 testing/replay.py --self-test
python3 testing/replay.py runs/demo/raw.csv --left 0.00017 --right 0.00017 > runs/demo/report.json
~~~

左右增量距离均值为位移，逐段取绝对值再求和为里程。电池功率按梯形积分转 Wh。脚本跳过重复和迟到帧，遇缺序、无效值、时钟回退、会话改变或间隔超过 100ms 切段，报告只覆盖有效区间。序号缺口数包括迟到槽位，不等同永久丢包。异常日志不能直接判通过。
