# V1.0 设计评审与修订记录

[版本首页](README.md) · [里程碑](roadmap.md) · [硬件放行条件](../../hardware/v1.0/README.md#6-评审与放行)

R1–R3 是同一车辆版本的设计修订。记录修订依据与验证证据，历史内容通过 Git 提交查阅。

| 修订 | 变更重点 |
|---|---|
| [R1](https://github.com/Mosslau/lattice/commit/08a47a8fb0dd8e155e17b411e37ed5174181f3bc) | 确定四轮遥控车架构、首版器件与预算 |
| [R2](https://github.com/Mosslau/lattice/commit/42141cb56afe7d24b66246ba13521b0aefbe0946) | 更新机械包络、三路供电、动力匹配和扩展要求 |
| [R3](https://github.com/Mosslau/lattice/commit/2d6955c3f252b563bc2f7ef0705adaa4390bf745) | 修订联锁、协议、质量预算和数据回放，实物验证待完成 |

## R2 问题在 R3 中的处理

以下为设计修改与待补证据。验收后补充实验编号、结果与对应提交。


| 编号 | 设计修订 | 尚需证据 |
|---|---|---|
| R2-01 | 双档限速、T19 | 电机带载曲线与连续温升 |
| R2-02 | [通信协议](../../communication/v1.0/README.md)、T18 | 手机协商及失败日志 |
| R2-03 | [P06–09 联锁](../../hardware/v1.0/wiring.md)、T12–13 | 器件封装、电路审核及释放波形 |
| R2-04 | [T17](../../hardware/v1.0/acceptance.md) | 最后令牌签发至撤驱的最坏时间 |
| R2-05 | [M01 商品比对](../../hardware/v1.0/BOM.md) | 商家图纸与直装 SKU 尚未锁定 |
| R2-06 | [逐件质量](../../hardware/v1.0/BOM.md) | 实称总重与轴荷 |
| R2-07 | 引脚重映射统一 | 焊桥、扫描和计数测试 |
| R2-08 | S02、T20 | 跨零、复电、回差与断线测试 |
| R2-09 | [实验记录](experiment.md)、T21 | 实测数据包和缺帧报告 |
