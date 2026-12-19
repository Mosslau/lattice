/* ring.c —— 固定容量环形缓冲与滑窗统计（ph16 project） */
#include "ring.h"

#include <math.h>

void ring_init(ring_t *r) {
    for (unsigned i = 0; i < RING_CAP; ++i) r->data[i] = 0.0;
    r->head = 0;
    r->tail = 0;
}

uint64_t ring_count(const ring_t *r) {
    return r->head - r->tail;
}

bool ring_push(ring_t *r, double v) {
    if (ring_count(r) == RING_CAP) return false;
    r->data[r->head & RING_MASK] = v;
    r->head = r->head + 1u;
    return true;
}

bool ring_pop(ring_t *r, double *out) {
    if (ring_count(r) == 0) return false;
    *out = r->data[r->tail & RING_MASK];
    r->tail = r->tail + 1u;
    return true;
}

window_stats_t ring_stats(const ring_t *r) {
    window_stats_t st = {0};
    uint64_t n = ring_count(r);
    if (n == 0) return st;
    double sum = 0.0, sum_sq = 0.0;
    double mn = r->data[r->tail & RING_MASK];
    double mx = mn;
    for (uint64_t i = 0; i < n; ++i) {
        double v = r->data[(r->tail + i) & RING_MASK];
        sum += v;
        sum_sq += v * v;
        if (v < mn) mn = v;
        if (v > mx) mx = v;
    }
    st.count = (unsigned)n;
    st.mean = sum / (double)n;
    st.min = mn;
    st.max = mx;
    double var = sum_sq / (double)n - st.mean * st.mean;
    st.std = var > 0.0 ? sqrt(var) : 0.0;
    return st;
}
