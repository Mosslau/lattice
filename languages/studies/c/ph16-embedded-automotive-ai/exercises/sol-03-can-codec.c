/* sol-03-can-codec.c —— 练习 3 参考实现：按 (bus,id) + DBC 位序编解码 CAN 信号（已实测）
 * cc -Wall -Wextra -std=c11 sol-03-can-codec.c -o /tmp/ph16c-sol03 -lm && /tmp/ph16c-sol03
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
    uint8_t start_bit;
    uint8_t length;
    bool big_endian;
    bool is_signed;
    double factor;
    double offset;
    double min, max;
} sig_t;

static const sig_t k_sigs[] = {
    /* 已知标准答案：start_bit 7, len 16, big-endian, factor 0.01 -> 0x0C 0x1C = 3100 -> 31.00 km/h */
    {"SP1", 0, 0x0B4, 7, 16, true, false, 0.01, 0.0, 0.0, 250.0},
    /* 小端 12 位，signed，factor 0.5, offset -20 */
    {"TORQ", 0, 0x0B4, 32, 12, false, true, 0.5, -20.0, -100.0, 100.0},
    /* 同一 id 在另一条总线：1 位开关 */
    {"DOOR", 1, 0x0B4, 7, 1, true, false, 1.0, 0.0, 0.0, 1.0},
};

static const sig_t *find_sig(uint8_t bus, uint16_t id, const char *name) {
    for (size_t i = 0; i < sizeof(k_sigs) / sizeof(k_sigs[0]); ++i) {
        if (k_sigs[i].bus == bus && k_sigs[i].id == id &&
            strcmp(k_sigs[i].name, name) == 0) return &k_sigs[i];
    }
    return NULL;
}

static uint64_t get_raw(const uint8_t f[8], const sig_t *s) {
    uint64_t raw = 0;
    if (s->big_endian) {
        unsigned p = s->start_bit;
        for (unsigned i = 0; i < s->length; ++i) {
            unsigned bit = (f[p / 8] >> (p % 8)) & 1u;
            raw = (raw << 1) | bit;
            p = (p % 8 == 0) ? p + 15 : p - 1;
        }
    } else {
        for (unsigned i = 0; i < s->length; ++i) {
            unsigned p = s->start_bit + i;
            unsigned bit = (f[p / 8] >> (p % 8)) & 1u;
            raw |= (uint64_t)bit << i;
        }
    }
    return raw;
}

static bool decode(const uint8_t f[8], const sig_t *s, double *out) {
    uint64_t raw = get_raw(f, s);
    int64_t sr = (int64_t)raw;
    if (s->is_signed && s->length < 64 && (raw & (1ULL << (s->length - 1)))) {
        sr = (int64_t)(raw | (~0ULL << s->length));
    }
    double v = (double)sr * s->factor + s->offset;
    if (v < s->min || v > s->max) return false;
    *out = v;
    return true;
}

static bool encode(uint8_t f[8], const sig_t *s, double v) {
    if (v < s->min || v > s->max) return false;
    int64_t raw = llround((v - s->offset) / s->factor);
    uint64_t mask = s->length == 64 ? ~0ULL : ((1ULL << s->length) - 1ULL);
    uint64_t u = (uint64_t)raw & mask;
    if (s->big_endian) {
        unsigned p = s->start_bit;
        for (unsigned i = 0; i < s->length; ++i) {
            uint64_t bit = (u >> (s->length - 1 - i)) & 1u;
            unsigned mask = 1u << (p % 8);
            if (bit) f[p / 8] |= (uint8_t)mask;
            else f[p / 8] &= (uint8_t)~mask;
            p = (p % 8 == 0) ? p + 15 : p - 1;
        }
    } else {
        for (unsigned i = 0; i < s->length; ++i) {
            unsigned p = s->start_bit + i;
            uint64_t bit = (u >> i) & 1u;
            if (bit) f[p / 8] |= (uint8_t)(1u << (p % 8));
            else f[p / 8] &= (uint8_t)~(1u << (p % 8));
        }
    }
    return true;
}

#define CHECK(c) do { if (!(c)) { printf("FAIL %d: %s\n", __LINE__, #c); return 1; } } while (0)

int main(void) {
    const sig_t *sp1 = find_sig(0, 0x0B4, "SP1");
    const sig_t *torq = find_sig(0, 0x0B4, "TORQ");
    const sig_t *door = find_sig(1, 0x0B4, "DOOR");
    CHECK(sp1 && torq && door);
    CHECK(find_sig(1, 0x0B4, "SP1") == NULL);

    /* 手工标准答案：字节 0=0x0C 字节 1=0x1C 的大端 16 位 = 3100 -> 31.00 */
    uint8_t f[8] = {0x0C, 0x1C, 0, 0, 0, 0, 0, 0};
    double v = 0;
    CHECK(decode(f, sp1, &v) && fabs(v - 31.0) < 1e-9);

    /* 正向往返：两个信号写进同一帧，互不干扰 */
    memset(f, 0, sizeof f);
    CHECK(encode(f, sp1, 88.25));
    CHECK(encode(f, torq, -35.5));
    double a = 0, b = 0;
    CHECK(decode(f, sp1, &a) && fabs(a - 88.25) < 1e-9);
    CHECK(decode(f, torq, &b) && fabs(b - (-35.5)) < 1e-9);

    /* 越界拒绝 */
    CHECK(!encode(f, sp1, 300.0));
    CHECK(!encode(f, torq, 200.0));
    memset(f, 0, sizeof f);
    CHECK(encode(f, door, 1.0));
    double d = 0;
    CHECK(decode(f, door, &d) && d == 1.0);

    printf("sol-03 OK: sp1=%.2f torq=%.2f door=%.0f\n", a, b, d);
    return 0;
}
