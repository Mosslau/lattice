# exercises/sol-04-multiplication-table.py —— 九九乘法表
# 原版环境：Python 3.13.12（macOS）
# 运行：python3 sol-04-multiplication-table.py

import sys

# 默认打印完整表，传入 3 时只打印前三行。
if len(sys.argv) == 1:
    rows = 9
elif len(sys.argv) == 2 and sys.argv[1] in list("123456789"):
    rows = int(sys.argv[1])
else:
    raise SystemExit("行数须为 1~9 的整数")

for i in range(1, rows + 1):
    for j in range(1, i + 1):
        print(f"{j}×{i}={i*j:<2}", end="  ")
    print()
