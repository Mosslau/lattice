/* sol-01-register-fields.c —— 练习 1 参考实现：MMIO 寄存器字段读写（已实测）
 * cc -Wall -Wextra -std=c11 sol-01-register-fields.c -o /tmp/ph16c-sol01 && /tmp/ph16c-sol01
 */
#include <stdint.h>
#include <stdio.h>

#define BIT(n) (1u << (n))
#define FIELD_MASK(width) ((1u << (width)) - 1u)
#define FIELD_GET(reg, shift, width) (((reg) >> (shift)) & FIELD_MASK(width))
#define FIELD_SET(reg, shift, width, value) \
    do { \
        (reg) = ((reg) & ~(FIELD_MASK(width) << (shift))) | \
               ((((uint32_t)(value)) & FIELD_MASK(width)) << (shift)); \
    } while (0)

#define CHECK(cond) do { if (!(cond)) { printf("FAIL at line %d: %s\n", __LINE__, #cond); return 1; } } while (0)

int main(void) {
    volatile uint32_t reg = 0;
    reg |= BIT(3);
    CHECK(reg == 0x8u);
    reg &= ~BIT(3);
    CHECK(reg == 0);
    reg ^= BIT(1);
    CHECK(reg == BIT(1));

    /* 经典外设字段：使能[0]、模式[1]、分频[5:2]（4 位） */
    volatile uint32_t ctrl = 0;
    FIELD_SET(ctrl, 0, 1, 1);
    FIELD_SET(ctrl, 2, 4, 0xAu);
    CHECK(FIELD_GET(ctrl, 0, 1) == 1u);
    CHECK(FIELD_GET(ctrl, 2, 4) == 0xAu);
    CHECK(ctrl == 0x29u); /* 0b0010_1001 */

    /* 改分频不能动其它位 */
    FIELD_SET(ctrl, 2, 4, 3u);
    CHECK(FIELD_GET(ctrl, 0, 1) == 1u);
    CHECK(ctrl == 0x0Du);

    /* 写入超宽值会被掩码截断到字段宽度内 */
    FIELD_SET(ctrl, 2, 4, 0xFFu);
    CHECK(FIELD_GET(ctrl, 2, 4) == 0xFu);
    CHECK(ctrl == 0x3Du);

    printf("ctrl=0x%08x enable=%u div=%u\n", ctrl,
           FIELD_GET(ctrl, 0, 1), FIELD_GET(ctrl, 2, 4));
    printf("sol-01 OK\n");
    return 0;
}
