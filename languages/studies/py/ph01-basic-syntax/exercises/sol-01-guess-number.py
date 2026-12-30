# exercises/sol-01-guess-number.py —— 猜数字游戏：随机 1~100，循环猜直到命中
# 原版环境：Python 3.13.12（macOS）
# 运行：python3 sol-01-guess-number.py   （交互输入猜测）

import random
import sys

# 测试时传入固定答案，正常游戏仍然随机出题。
if len(sys.argv) == 1:
    secret = random.randint(1, 100)
else:
    try:
        secret = int(sys.argv[1])
    except ValueError:
        raise SystemExit("答案必须是 1~100 的整数")
    if len(sys.argv) != 2 or not 1 <= secret <= 100:
        raise SystemExit("请只提供一个 1~100 的整数")
attempts = 0

print("猜一个 1-100 之间的数字！")

while True:
    try:
        guess = int(input("你的猜测: "))
    except EOFError:
        break
    except ValueError:
        print("请输入整数")
        continue
    attempts += 1

    if guess < secret:
        print("太小了！")
    elif guess > secret:
        print("太大了！")
    else:
        print(f"猜对了！共尝试 {attempts} 次。")
        break
