/* dbc.c —— 极简 DBC 信号字典：大端位域、factor/offset、按 (bus,id) 查表（ph16 project） */
#include "dbc.h"

#include <math.h>
#include <string.h>

typedef struct {
    const char *name;
    uint8_t bus;
    uint16_t id;
    uint8_t start_bit;
    uint8_t length;
    bool big_endian;
    double factor;
    double offset;
    double min;
    double max;
} sig_t;

static const sig_t k_speed = {
    "SP1", 0, MSG_SPEED_ID, 7, 16, true, 0.01, 0.0, 0.0, 250.0,
};
static const sig_t k_ign = {
    "IGN", 0, MSG_IGN_ID, 7, 1, true, 1.0, 0.0, 0.0, 1.0,
};

static uint64_t get_raw(const uint8_t frame[8], const sig_t *s) {
    uint64_t raw = 0;
    unsigned p = s->start_bit;
    for (unsigned i = 0; i < s->length; ++i) {
        unsigned bit = (frame[p / 8] >> (p % 8)) & 1u;
        raw = (raw << 1) | bit;
        p = (p % 8 == 0u) ? p + 15u : p - 1u;
    }
    return raw;
}

static void put_raw(uint8_t frame[8], const sig_t *s, uint64_t raw) {
    unsigned p = s->start_bit;
    for (unsigned i = 0; i < s->length; ++i) {
        unsigned mask = 1u << (p % 8);
        uint64_t bit = (raw >> (s->length - 1 - i)) & 1u;
        if (bit) frame[p / 8] |= (uint8_t)mask;
        else frame[p / 8] &= (uint8_t)~mask;
        p = (p % 8 == 0u) ? p + 15u : p - 1u;
    }
}

static bool decode_phys(const uint8_t frame[8], const sig_t *s, double *out) {
    uint64_t raw = get_raw(frame, s);
    double v = (double)raw * s->factor + s->offset;
    if (v < s->min || v > s->max) return false;
    *out = v;
    return true;
}

static bool encode_phys(uint8_t frame[8], const sig_t *s, double phys) {
    if (phys < s->min || phys > s->max) return false;
    long long r = llround((phys - s->offset) / s->factor);
    uint64_t mask = (s->length == 64) ? ~0ULL : ((1ULL << s->length) - 1ULL);
    put_raw(frame, s, (uint64_t)r & mask);
    return true;
}

bool dbc_encode_speed(double kmh, uint8_t frame[8]) {
    memset(frame, 0, 8);
    if (!encode_phys(frame, &k_speed, kmh)) return false;
    return get_raw(frame, &k_speed) == (uint64_t)llround(kmh / k_speed.factor);
}

bool dbc_decode_speed(uint8_t bus, uint16_t id, const uint8_t frame[8], double *kmh) {
    if (bus != k_speed.bus || id != k_speed.id) return false;
    return decode_phys(frame, &k_speed, kmh);
}

bool dbc_encode_ign(bool on, uint8_t frame[8]) {
    memset(frame, 0, 8);
    return encode_phys(frame, &k_ign, on ? 1.0 : 0.0);
}

bool dbc_decode_ign(uint8_t bus, uint16_t id, const uint8_t frame[8], bool *on) {
    if (bus != k_ign.bus || id != k_ign.id) return false;
    double v = 0.0;
    if (!decode_phys(frame, &k_ign, &v)) return false;
    *on = v > 0.5;
    return true;
}
