# exercises/sol-02-grade-judge.py —— 成绩等级判定：分数 → A/B/C/D/F
# 原版环境：Python 3.13.12（macOS）
# 运行：python3 sol-02-grade-judge.py


def get_grade(score):
    """根据分数返回等级。"""
    if not 0 <= score <= 100:
        return '无效'
    if score >= 90:
        return 'A'
    elif score >= 80:
        return 'B'
    elif score >= 70:
        return 'C'
    elif score >= 60:
        return 'D'
    else:
        return 'F'


scores = [95, 82, 67, 54, 78, 91, -1, 101]
for i, s in enumerate(scores):
    print(f"学生 {i+1}: 分数={s}, 等级={get_grade(s)}")
