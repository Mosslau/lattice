/* project/calculator.c —— 命令行计算器（阶段项目）
 * 原版环境：Apple clang（gcc 兼容），C99
 * 编译：gcc -Wall -Wextra -std=c99 calculator.c -o calculator
 * 运行：./calculator   （循环读入中缀算式如 3 + 4，输入 q 退出）
 */
#include <stdio.h>
#include <string.h>

int main(void) {
    char line[128];
    double a, b;
    char op, extra;

    printf("命令行计算器（中缀算式如 3 + 4，输入 q 退出）\n");
    for (;;) {
        printf("> ");
        if (fgets(line, sizeof(line), stdin) == NULL) {
            break;  /* EOF */
        }
        /* 一行超出缓冲区时丢弃余下部分，避免当作下一条命令。 */
        if (!strchr(line, '\n')) {
            int ch = getchar();
            if (ch != EOF && ch != '\n') {
                while ((ch = getchar()) != EOF && ch != '\n') {
                    /* 跳过本行 */
                }
                printf("错误: 输入过长\n");
                continue;
            }
        }
        /* 末尾的 %c 跳过空白后尝试读取多余字符。 */
        if (sscanf(line, " %c %c", &op, &extra) == 1 && (op == 'q' || op == 'Q')) {
            break;
        }
        /* 解析中缀算式：<数> <运算符> <数> */
        if (sscanf(line, "%lf %c %lf %c", &a, &op, &b, &extra) != 3) {
            printf("错误: 输入格式不正确，应为 <数> <运算符> <数>\n");
            continue;
        }
        switch (op) {
            case '+': printf("%.2f\n", a + b); break;
            case '-': printf("%.2f\n", a - b); break;
            case '*': printf("%.2f\n", a * b); break;
            case '/':
                if (b != 0.0)
                    printf("%.2f\n", a / b);
                else
                    printf("错误: 除数为零\n");
                break;
            default: printf("不支持的操作符 '%c'\n", op); break;
        }
    }
    printf("再见\n");
    return 0;
}
