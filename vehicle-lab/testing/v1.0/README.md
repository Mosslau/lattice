# V1.0 测试与日志回放

[测试首页](../README.md) · [版本首页](../../docs/v1.0/README.md) · [验收表](../../hardware/v1.0/acceptance.md)

在仓库根目录执行合成自测，只需 Python 3 标准库。

```bash
python3 vehicle-lab/testing/v1.0/replay.py --self-test
```

[replay.py](replay.py) 汇总有效片段的里程、位移和能耗，报告重复帧、乱序和时间异常。处理实车日志前核对[字段与标定参数](../../docs/v1.0/experiment.md)。自测结果仅用于验证回放程序。
