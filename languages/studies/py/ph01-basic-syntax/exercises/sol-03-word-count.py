# exercises/sol-03-word-count.py —— 词频统计：统计字符串中每个单词出现次数
# 原版环境：Python 3.13.12（macOS）
# 运行：python3 sol-03-word-count.py

text = "Apple banana apple orange BANANA apple"
words = text.casefold().split()

freq = {}
for w in words:
    freq[w] = freq.get(w, 0) + 1    # dict.get 提供默认值

for word, count in sorted(freq.items()):
    print(f"{word}: {count}")
