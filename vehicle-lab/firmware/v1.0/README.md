# F103 底盘控制器 · R5-08 / 09

[接插件与默认电平](../../hardware/v1.0/wiring.md) · [T26 并发验收](../../hardware/v1.0/acceptance.md) · [CAN 矩阵](../../communication/v3.0/README.md)

## 跨版本引脚分配

下表是预分配。焊桥、复用寄存器、板级占用及输入电平以实板和 CubeMX 导出结果复核。各版增量继承前版，跨节点同名引脚互不相连。

| 首用 | 节点与引脚 | 外设和职责 | 约束 |
|---|---|---|---|
| V1 | F103 PA8/9、PA0 | TIM1 CH1/2 电机，TIM2 CH1 舵机 | PWM 分时基，门前与门后分别测量 |
| V1 | F103 PA6/7、PB6/7 | TIM3、TIM4 硬件正交 | 100Hz 展开模差，禁止逐边中断，保留 SWD |
| V1 | F103 PC8/9、PC4、PC11/12 | 双 DIR、驱动请求、转向许可、总许可 | 默认下拉，重启不恢复授权 |
| V1 | F103 PC5/6/7、PC10 | 急停、人工使能、后轨反馈、令牌脉冲 | 禁用定时器和 DMA 自动续期 |
| V1 | F103 PA1/4、PA5 | ADC 监测两轨，板载 LED | 审核分压和上电钳位 |
| V1 | F103 PB8/9 | 重映射 I²C1，INA226 0x40、AS5600 0x36 | 地址按实板确认，CAN 不重映射 |
| V1 | F103 PA2/3、PB10/11 | USART2 至 ST-LINK VCP，USART3 至 ESP32 GPIO16/17 | 115200 8N1，禁止流控抢占 SPI2，USART1 不分配 |
| V1 | F103 PA13/14 | SWD | 保留调试，禁止把调试器当作停驱保障 |
| V2 | F103 PB13/14/15，PB12、PC2 | SPI2 时钟、MISO、MOSI，两个 GPIO 片选 | BMI088 加速度计与陀螺仪分别片选。单片选 IMU 可释放 PC2。PC3 预留一个数据就绪输入，第二路先轮询 |
| V2 | ESP32 GPIO18/19/23、27 | 可选 SD SPI 时钟、MISO、MOSI、CS | 只在 WROOM-32E 实板验证后启用，避开下载与启动配置脚。缓存写入不占底盘 SPI |
| V3 | F103 PA11/12 | bxCAN RX/TX 加外置收发器 | 禁用片上 USB，ST-LINK 独立 USB 转串口可留用 |
| V3 | G431 PB8/9 候选 | FDCAN1 RX/TX，经典 CAN 模式 | 核实板上焊桥、AF 与跳线，无冲突再接 3.3V 收发器。该 MCU 的 I²C 不占此对脚 |

计时建议用 SysTick 作毫秒节拍，细分时间用已验证的自由运行计数源并处理回绕、调试停表和主频变化。TIM1～4 不重复分配。SPI2 与 USART 等的 DMA 另查通道表，首版不假设可同时开 DMA。

依据 [UM1724 表 27](https://www.st.com/resource/en/user_manual/dm00105823-stm32-nucleo64-boards-mb1136-stmicroelectronics.pdf)、[F103RB](https://www.st.com/resource/en/datasheet/stm32f103rb.pdf)、[G431RB](https://www.st.com/resource/en/datasheet/stm32g431rb.pdf) 和 [ESP32-DevKitC](https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32/esp32-devkitc/user_guide.html)。板卡版本、引脚导出表、跳线照片和无冲突报告随实验归档。

## 资源分配与失败条件

| 预算 | 分配假设 | T26 证据 |
|---|---|---|
| Flash 128KiB | 使用 ≤96KiB。启动与驱动 32、控制与联锁 24、协议 24、标定及诊断 16 | 链接 map 的只读段及初始化数据加载镜像，含引导和保留页 |
| SRAM 20KiB | 上限 14KiB。静态状态 4、双串口与 CAN 3、日志 2、栈 4、临时缓冲 1。运行期无堆分配 | 合并 .data、.bss、保留区、栈和中断嵌套，若缓冲已含在段内只算一次。记录栈水位和越界标志 |
| CPU 72MHz | 10ms 共 720,000 周期，目标忙时 ≤504,000。安全与采集 2ms、控制 2ms、通信 2ms、诊断 1ms | 连续 20 分钟双轮峰值计数和串口压力测试，记录最大值、P99、超期数与队列水位。不得漏控制周期 |
| 串口 | 115200 8N1 每方向 11,520B/s。20Hz 时按每帧 128B 加 12B 令牌约 2,800B/s，另测转义与诊断开销 | 日志拥塞可丢弃并计数，控制超时锁止。20Hz 行程数据和 100Hz 标定片段分开录制 |

上限是项目目标。分别注入 I²C 超时、SPI 读失败、无线重连、CAN 持续接收和队列满。ISR 只收发及打点，健康循环末尾独占 PC10。先关闭非必要日志、把缓存移至 ESP32，再评估换板。不得减少超时、急停或反馈检查来通过测试。
