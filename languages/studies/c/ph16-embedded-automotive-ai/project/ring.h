/* ring.h —— 固定容量环形缓冲与滑窗统计（ph16 project） */
#ifndef PH16_RING_H
#define PH16_RING_H

#include <stdbool.h>
#include <stdint.h>

#define RING_CAP 16u
#define RING_MASK (RING_CAP - 1u)

typedef struct {
    double data[RING_CAP];
    volatile uint64_t head;
    volatile uint64_t tail;
} ring_t;

typedef struct {
    double mean;
    double min;
    double max;
    double std;
    unsigned count;
} window_stats_t;

void ring_init(ring_t *r);
uint64_t ring_count(const ring_t *r);
bool ring_push(ring_t *r, double v);
bool ring_pop(ring_t *r, double *out);
window_stats_t ring_stats(const ring_t *r);

#endif
