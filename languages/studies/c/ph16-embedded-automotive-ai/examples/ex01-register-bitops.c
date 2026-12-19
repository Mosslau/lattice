/* ex01-register-bitops.c —— 嵌入式 C 的寄存器与位操作（ph16 示例 1，已在本环境实测）
 *
 * 编译运行：
 *   cc -Wall -Wextra -std=c11 ex01-register-bitops.c -o /tmp/ph16c-ex01 && /tmp/ph16c-ex01
 *
 * 教学点：
 *   ① volatile：硬件寄存器每次读写都必须真实发生，编译器不能缓存或删除；
 *   ② 位域宏：置位 |=、清位 &= ~、取值 >> & mask —— 不碰别的位；
 *   ③ 固定宽度 uint32_t：寄存器宽度不随平台变化；
 *   ④ 静态断言（_Static_assert）把“寄存器必须 32 位”钉死在编译期。
 */
#include <stdint.h>
#include <stdio.h>

/* 用数组模拟一块 4 个 32 位寄存器的 MMIO 窗口：CTRL / STATUS / INT_EN / INT_FLAG */
#define REG_CTRL 0u
#define REG_STATUS 1u
#define REG_INT_EN 2u
#define REG_INT_FLAG 3u
#define REG_COUNT 4u

#define BIT(n) (1u << (n))

/* CTRL 字段：bit[0] ENABLE，bit[1] MODE，bits[4:2] 分频（0..7），bits[15:8] 阈值 */
#define CTRL_ENABLE BIT(0)
#define CTRL_MODE BIT(1)
#define CTRL_DIV_SHIFT 2u
#define CTRL_DIV_MASK 0x7u
#define CTRL_THRESH_SHIFT 8u
#define CTRL_THRESH_MASK 0xFFu

/* STATUS：bit[0] READY，bit[1] BUSY，bit[7] ERROR */
#define STATUS_READY BIT(0)
#define STATUS_BUSY BIT(1)
#define STATUS_ERROR BIT(7)

typedef struct {
    volatile uint32_t regs[REG_COUNT];
} mmio_block_t;

_Static_assert(sizeof(uint32_t) == 4, "寄存器必须按 32 位访问");
_Static_assert(sizeof(mmio_block_t) == 16, "寄存器块布局与硬件约定一致");

static inline void reg_set_bit(volatile uint32_t *reg, unsigned bit) {
    *reg |= BIT(bit);
}

static inline void reg_clear_bit(volatile uint32_t *reg, unsigned bit) {
    *reg &= ~BIT(bit);
}

static inline unsigned reg_get_bit(volatile uint32_t *reg, unsigned bit) {
    return (*reg >> bit) & 1u;
}

static inline void reg_write_field(volatile uint32_t *reg, uint32_t mask,
                                   unsigned shift, uint32_t value) {
    *reg = (*reg & ~(mask << shift)) | ((value & mask) << shift);
}

static inline uint32_t reg_read_field(volatile uint32_t *reg, uint32_t mask,
                                      unsigned shift) {
    return (*reg >> shift) & mask;
}

static void dump_reg(const char *name, uint32_t v) {
    printf("%-8s = 0x%08x  (bits:", name, v);
    for (int i = 31; i >= 0; --i) printf("%u", (v >> i) & 1u);
    printf(")\n");
}

int main(void) {
    mmio_block_t dev = {{0}};
    volatile uint32_t *c = &dev.regs[REG_CTRL];

    printf("== 寄存器复位 ==\n");
    for (unsigned i = 0; i < REG_COUNT; ++i) {
        printf("regs[%u] = 0x%08x\n", i, dev.regs[i]);
    }

    /* 配置 CTRL：使能 + 分频 3 + 阈值 64 */
    reg_set_bit(c, 0);                          /* ENABLE */
    reg_write_field(c, CTRL_DIV_MASK, CTRL_DIV_SHIFT, 3u);
    reg_write_field(c, CTRL_THRESH_MASK, CTRL_THRESH_SHIFT, 64u);
    printf("\n== 配置 CTRL（ENABLE=1, DIV=3, THRESH=64）==\n");
    dump_reg("CTRL", dev.regs[REG_CTRL]);
    printf("ENABLE=%u DIV=%u THRESH=%u\n",
           reg_get_bit(c, 0),
           reg_read_field(c, CTRL_DIV_MASK, CTRL_DIV_SHIFT),
           reg_read_field(c, CTRL_THRESH_MASK, CTRL_THRESH_SHIFT));

    /* 只改 MODE，不动其它字段 */
    reg_set_bit(c, 1);
    printf("\n== 置 MODE 后 ==\n");
    dump_reg("CTRL", dev.regs[REG_CTRL]);

    /* 状态寄存器：模拟硬件就绪后置 READY、清 BUSY */
    dev.regs[REG_STATUS] = STATUS_READY | STATUS_BUSY;
    reg_clear_bit(&dev.regs[REG_STATUS], 1);
    printf("\n== 状态位模拟 ==\n");
    dump_reg("STATUS", dev.regs[REG_STATUS]);
    printf("READY=%u BUSY=%u ERROR=%u\n",
           reg_get_bit(&dev.regs[REG_STATUS], 0),
           reg_get_bit(&dev.regs[REG_STATUS], 1),
           reg_get_bit(&dev.regs[REG_STATUS], 7));

    /* 再清一个字段，确认不误伤相邻位 */
    reg_write_field(c, CTRL_DIV_MASK, CTRL_DIV_SHIFT, 0u);
    reg_clear_bit(c, 0);
    printf("\n== 清 DIV 与 ENABLE 后 ==\n");
    dump_reg("CTRL", dev.regs[REG_CTRL]);

    return 0;
}
