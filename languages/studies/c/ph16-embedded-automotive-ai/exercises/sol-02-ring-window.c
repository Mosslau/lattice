/* sol-02-ring-window.c —— 练习 2 参考实现：环形缓冲区 + 滑窗统计（已实测）
 * cc -Wall -Wextra -std=c11 sol-02-ring-window.c -o /tmp/ph16c-sol02 && /tmp/ph16c-sol02
 */
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define CAP 8u
#define MASK (CAP - 1u)

typedef struct {
    double buf[CAP];
    uint64_t head, tail;
} ring_t;

static bool push(ring_t *r, double v) {
    if (r->head - r->tail == CAP) return false;
    r->buf[r->head & MASK] = v;
    r->head++;
    return true;
}

static bool pop(ring_t *r, double *out) {
    if (r->head == r->tail) return false;
    *out = r->buf[r->tail & MASK];
    r->tail++;
    return true;
}

static bool peek_at(const ring_t *r, unsigned offset, double *out) {
    if (offset >= r->head - r->tail) return false;
    *out = r->buf[(r->tail + offset) & MASK];
    return true;
}

static double window_mean(const ring_t *r) {
    uint64_t n = r->head - r->tail;
    if (n == 0) return 0.0;
    double s = 0.0;
    for (unsigned i = 0; i < (unsigned)n; ++i) {
        double v;
        peek_at(r, i, &v);
        s += v;
    }
    return s / (double)n;
}

static int window_max(const ring_t *r) {
    uint64_t n = r->head - r->tail;
    if (n == 0) return -1;
    double m = -1e300, v;
    for (unsigned i = 0; i < (unsigned)n; ++i) {
        peek_at(r, i, &v);
        if (v > m) m = v;
    }
    return (int)m;
}

#define CHECK(c) do { if (!(c)) { printf("FAIL %d: %s\n", __LINE__, #c); return 1; } } while (0)

int main(void) {
    ring_t r;
    memset(&r, 0, sizeof r);
    CHECK(window_max(&r) == -1);
    for (int i = 0; i < 8; ++i) CHECK(push(&r, (double)i));
    CHECK(!push(&r, 99.0));
    CHECK(window_mean(&r) == 3.5);
    CHECK(window_max(&r) == 7);
    double v = 0;
    for (int i = 0; i < 4; ++i) {
        CHECK(pop(&r, &v));
        CHECK(v == (double)i);
    }
    CHECK(window_mean(&r) == 5.5);
    CHECK(window_max(&r) == 7);
    CHECK(push(&r, 100.0));
    CHECK(window_max(&r) == 100);
    for (int i = 0; i < 5; ++i) CHECK(pop(&r, &v));
    CHECK(r.head == r.tail);
    printf("sol-02 OK (mean=%.1f max=100)\n", 5.5);
    return 0;
}
