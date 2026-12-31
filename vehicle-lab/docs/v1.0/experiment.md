# V1.0 轮速实验与行程归档

[版本首页](README.md) · [通用实验模板](../experiment.md) · [台架与落地条件](../../hardware/v1.0/acceptance.md)

## 第一次实验 · 轮速与里程

先按 M2、M3 的台架要求验证停驱与防自启，通过后再做地面测量。

1. 记录轮径、轮距和每个后轮转一圈对应的编码器计数。架空底盘，手转左右后轮，检查方向和一圈的实际读数。
2. 以低速分别验证启动、停止、独立急停和控制指令超时。确认恢复通信后不会自行启动，再进入封闭场地。
3. 直行一段已量好的距离，串口记录会话、序号、单调时间戳、左右轮计数增量、目标速度与控制状态。保留三次独立运行的原始日志。
4. 单轮路程等于累计计数增量乘以轮周长再除以每圈计数。取左右轮路程均值，与卷尺测距对比，记录绝对误差和相对误差。架空数据只用于校验计数。
5. 用同一份日志离线重算，检查结果能否复现。将缺帧、打滑和左右轮差异写入[记录](../experiment.md)，把分析脚本放入[项目 A](../../../projects/vehicle-data-analysis/)。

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

在 vehicle-lab 下运行[回放](../../testing/v1.0/replay.py)，示例参数用左右实测米/计数替换。

~~~bash
python3 testing/v1.0/replay.py --self-test
python3 testing/v1.0/replay.py runs/demo/raw.csv --left 0.00017 --right 0.00017 > runs/demo/report.json
~~~

左右增量距离均值为位移，逐段取绝对值再求和为里程。电池功率按梯形积分转 Wh。脚本跳过重复和迟到帧，遇缺序、无效值、时钟回退、会话改变或间隔超过 100ms 切段，报告只覆盖有效区间。序号缺口数包括迟到槽位，不等同永久丢包。异常日志不能直接判通过。
