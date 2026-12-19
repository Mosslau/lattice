/* ex02-can-dbc-decode.c —— CAN 帧与 DBC 信号位解码（ph16 示例 2，已在本环境实测）
 *
 * 编译运行：
 *   cc -Wall -Wextra -std=c11 ex02-can-dbc-decode.c -o /tmp/ph16c-ex02 && /tmp/ph16c-ex02
 *
 * 教学点：
 *   ① CAN 帧只有 (bus, id, 8 字节)，没有单位；必须按 (bus, id) 查 DBC 定义再解码；
 *   ② DBC 两种位序：@1 Intel 小端（start_bit 是 LSB，byte=bit/8, pos=bit%8）；
 *      @0 Motorola 大端（锯齿位号：start_bit 是 MSB 所在位号，
 *      字节内从 bit7 走到 bit0 后跳到下一字节 bit7）；
 *   ③ 物理值 = 原始值 × factor + offset；越界判无效；
 *   ④ 同一个 ID 在不同总线上可以含义不同 —— 只按 id 查表必翻车；
 *   ⑤ 正向编码与解析共用同一张表，往返验证。
 */
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    const char *name;
    uint8_t bus;
    uint16_t id;
    uint8_t dlc;
} msg_desc_t;

typedef struct {
    const char *name;
    uint8_t msg_index;
    uint8_t start_bit;
    uint8_t length;
    bool big_endian;   /* DBC @0 = true / @1 = false */
    bool is_signed;
    double factor;
    double offset;
    double min;
    double max;
    const char *unit;
} sig_desc_t;

/* 用一张最小信号字典模拟 DBC：两条总线上的 0x0AA 含义不同 */
static const msg_desc_t k_msgs[] = {
    {"VSC1F01", 0, 0x0AA, 8},   /* 动力总线：四轮轮速 */
    {"BODY_0AA", 1, 0x0AA, 8},  /* 车身总线：车门状态（同 ID 不同含义） */
    {"VSC1S03", 0, 0x0B4, 8},   /* 动力总线：车速 */
};
#define MSG_COUNT (sizeof(k_msgs) / sizeof(k_msgs[0]))

static const sig_desc_t k_sigs[] = {
    /* 四个轮速：大端 16 位，factor 0.01，0..300 km/h */
    {"VXFL", 0, 7, 16, true, false, 0.01, 0.0, 0.0, 300.0, "km/h"},
    {"VXFR", 0, 23, 16, true, false, 0.01, 0.0, 0.0, 300.0, "km/h"},
    {"VXRL", 0, 39, 16, true, false, 0.01, 0.0, 0.0, 300.0, "km/h"},
    {"VXRR", 0, 55, 16, true, false, 0.01, 0.0, 0.0, 300.0, "km/h"},
    /* 车身总线同 ID 的一个位信号 */
    {"DOOR_OPEN", 1, 7, 1, true, false, 1.0, 0.0, 0.0, 1.0, "bool"},
    /* 车速：大端 16 位，factor 0.01，0..250 km/h */
    {"SP1", 2, 7, 16, true, false, 0.01, 0.0, 0.0, 250.0, "km/h"},
    /* 一个 Intel 小端示例信号：电机温度 -40..150 ℃，offset -40 */
    {"MOT_TEMP", 2, 32, 16, false, false, 0.1, -40.0, -40.0, 150.0, "C"},
};
#define SIG_COUNT (sizeof(k_sigs) / sizeof(k_sigs[0]))

static int find_msg(uint8_t bus, uint16_t id) {
    for (size_t i = 0; i < MSG_COUNT; ++i) {
        if (k_msgs[i].bus == bus && k_msgs[i].id == id) return (int)i;
    }
    return -1;
}

/* 按位序从 8 字节帧中取 length 位原始值（返回 uint64_t，高位补零） */
static uint64_t extract_bits(const uint8_t frame[8], const sig_desc_t *s) {
    uint64_t raw = 0;
    if (s->big_endian) {
        /* Motorola：start_bit 是 MSB 位号，位号在字节内 7→0，然后跳下一字节 7 */
        unsigned p = s->start_bit;
        for (unsigned i = 0; i < s->length; ++i) {
            unsigned byte = p / 8u;
            unsigned pos = p % 8u;
            uint64_t bit = (frame[byte] >> pos) & 1u;
            raw = (raw << 1) | bit;
            p = (pos == 0u) ? p + 15u : p - 1u;
        }
    } else {
        /* Intel 位号：start_bit 是最低位，位号在字节内从低到高 */
        for (unsigned i = 0; i < s->length; ++i) {
            unsigned p = (unsigned)s->start_bit + i;
            unsigned byte = p / 8u;
            unsigned pos = p % 8u;
            uint64_t bit = (frame[byte] >> pos) & 1u;
            raw |= bit << i;
        }
    }
    return raw;
}

static void insert_bits(uint8_t frame[8], const sig_desc_t *s, uint64_t raw) {
    if (s->big_endian) {
        unsigned p = s->start_bit;
        for (unsigned i = 0; i < s->length; ++i) {
            unsigned byte = p / 8u;
            unsigned pos = p % 8u;
            uint64_t bit = (raw >> (s->length - 1 - i)) & 1u;
            if (bit) frame[byte] |= (uint8_t)(1u << pos);
            p = (pos == 0u) ? p + 15u : p - 1u;
        }
    } else {
        for (unsigned i = 0; i < s->length; ++i) {
            unsigned p = (unsigned)s->start_bit + i;
            unsigned byte = p / 8u;
            unsigned pos = p % 8u;
            uint64_t bit = (raw >> i) & 1u;
            if (bit) frame[byte] |= (uint8_t)(1u << pos);
        }
    }
}

static bool decode_signal(const uint8_t frame[8], const sig_desc_t *s, double *phys) {
    uint64_t raw = extract_bits(frame, s);
    int64_t sraw = (int64_t)raw;
    if (s->is_signed && s->length < 64 && (raw & (1ULL << (s->length - 1)))) {
        sraw = (int64_t)(raw | (~0ULL << s->length));
    }
    double v = (double)sraw * s->factor + s->offset;
    if (v < s->min || v > s->max) return false;
    *phys = v;
    return true;
}

static bool encode_signal(uint8_t frame[8], const sig_desc_t *s, double phys) {
    if (phys < s->min || phys > s->max) return false;
    double r = (phys - s->offset) / s->factor;
    long long rr = (long long)llround(r);
    uint64_t raw = (uint64_t)rr & ((s->length == 64) ? ~0ULL : ((1ULL << s->length) - 1));
    insert_bits(frame, s, raw);
    return true;
}

static void print_frame(const uint8_t frame[8]) {
    for (int i = 0; i < 8; ++i) printf("%02X%s", frame[i], i == 7 ? "" : " ");
}

static void print_sig(const char *tag, const sig_desc_t *s, const uint8_t frame[8]) {
    double v = 0.0;
    bool ok = decode_signal(frame, s, &v);
    printf("%s %-8s valid=%d phys=%.2f %s\n", tag, s->name, ok, v, s->unit);
}

int main(void) {
    /* ---- 1) 画一条 0x0B4 帧并交错编码两个不同位序信号 ---- */
    uint8_t frame[8];
    memset(frame, 0, 8);
    const sig_desc_t *sp1 = &k_sigs[5];
    const sig_desc_t *temp = &k_sigs[6];
    encode_signal(frame, sp1, 36.5);
    /* 电机温度是 Intel 小端 16 位，起始位 32（byte 4 的 LSB）；factor 0.1 */
    encode_signal(frame, temp, 85.0);

    printf("== 帧 1：bus=0 id=0x0B4 VSC1S03 ==\n");
    printf("raw: ");
    print_frame(frame);
    printf("\n");
    print_sig("[dec]", sp1, frame);
    print_sig("[dec]", temp, frame);

    /* ---- 2) 同一 ID、不同总线：按 (bus, id) 查表 ---- */
    uint8_t frame_bus1[8] = {0};
    const sig_desc_t *door = &k_sigs[4];
    encode_signal(frame_bus1, door, 1.0);
    printf("\n== 帧 2：bus=1 id=0x0AA BODY_0AA（同 ID，另一条总线）==\n");
    printf("raw: ");
    print_frame(frame_bus1);
    printf("\n");
    int mi0 = find_msg(0, 0x0AA);
    int mi1 = find_msg(1, 0x0AA);
    printf("lookup(bus=0,id=0x0AA) -> %s\n", mi0 >= 0 ? k_msgs[mi0].name : "(none)");
    printf("lookup(bus=1,id=0x0AA) -> %s\n", mi1 >= 0 ? k_msgs[mi1].name : "(none)");
    print_sig("[dec]", door, frame_bus1);
    printf("若只按 id 不分总线，0x0AA 会被错解成动力总线上的轮速布局\n");

    /* ---- 3) 四轮轮速大端编码与往返 ---- */
    uint8_t wheel_frame[8];
    memset(wheel_frame, 0, 8);
    const double speeds[4] = {32.4, 32.5, 31.9, 32.2};
    for (int i = 0; i < 4; ++i) {
        encode_signal(wheel_frame, &k_sigs[i], speeds[i]);
    }
    printf("\n== 帧 3：bus=0 id=0x0AA VSC1F01 四轮轮速 ==\n");
    printf("raw: ");
    print_frame(wheel_frame);
    printf("\n");
    for (int i = 0; i < 4; ++i) {
        double v = -1.0;
        bool ok = decode_signal(wheel_frame, &k_sigs[i], &v);
        printf("  %-5s valid=%d %.2f km/h (期望 %.2f)\n", k_sigs[i].name, ok, v, speeds[i]);
    }

    /* ---- 4) 越界检测 ---- */
    printf("\n== 越界与无效值 ==\n");
    uint8_t bad[8] = {0};
    encode_signal(bad, sp1, 250.0);
    print_sig("[dec 250.0]", sp1, bad);
    uint8_t bad2[8] = {0};
    /* 直接填 300 km/h 原始值：30000 超过 DBC min/max 判断的 250 */
    insert_bits(bad2, sp1, 30000);
    print_sig("[dec 300.0]", sp1, bad2);

    return 0;
}
