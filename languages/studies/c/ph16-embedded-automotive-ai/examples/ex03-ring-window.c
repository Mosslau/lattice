/* ex03-ring-window.c —— 环形缓冲区与滑窗特征（ph16 示例 3，已在本环境实测）
 *
 * 编译运行：
 *   cc -Wall -Wextra -std=c11 ex03-ring-window.c -o /tmp/ph16c-ex03 && /tmp/ph16c-ex03
 *
 * 教学点：
 *   ① 环形缓冲区固定容量、无堆分配：容量取 2 的幂，用 & mask 代替取模；
 *   ② head/tail 用单调递增的 64 位计数，空满判定不用浪费一个槽位；
 *   ③ 单生产者单消费者（SPSC）时，生产者只写 head、消费者只写 tail，无需锁；
 *   ④ 滑动窗口特征（均值 / 最小 / 最大 / 方差）只保留最近 N 个样本。
 */
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#define RING_CAP 8u          /* 必须是 2 的幂 */
#define RING_MASK (RING_CAP - 1u)

typedef struct {
    double data[RING_CAP];
    /* 用 volatile 模拟编译器屏障的可见性；真实多核需 stdatomic / 内存屏障 */
    volatile uint64_t head;  /* 只由生产者写 */
    volatile uint64_t tail;  /* 只由消费者写 */
} ring_t;

static inline uint64_t ring_count(const ring_t *r) {
    return r->head - r->tail;
}

bool ring_push(ring_t *r, double v) {
    if (ring_count(r) == RING_CAP) return false;   /* 满：丢新值（也可选丢旧值） */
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

typedef struct {
    double sum;
    double sum_sq;
    double min;
    double max;
    unsigned count;
} window_t;

void window_reset(window_t *w) {
    w->sum = w->sum_sq = 0.0;
    w->min = 0.0;
    w->max = 0.0;
    w->count = 0;
}

void window_push(window_t *w, double v) {
    if (w->count == 0) {
        w->min = w->max = v;
    } else {
        if (v < w->min) w->min = v;
        if (v > w->max) w->max = v;
    }
    w->sum += v;
    w->sum_sq += v * v;
    w->count++;
}

double window_mean(const window_t *w) {
    return w->count ? w->sum / (double)w->count : 0.0;
}

double window_std(const window_t *w) {
    if (w->count < 2) return 0.0;
    double mean = window_mean(w);
    double var = w->sum_sq / (double)w->count - mean * mean;
    return var > 0.0 ? sqrt(var) : 0.0;
}

int main(void) {
    ring_t ring = {.data = {0}, .head = 0, .tail = 0};
    printf("== 环形缓冲区：容量 %u，连续压入 12 个值 ==\n", RING_CAP);
    double pushed = 0.0;
    for (int i = 0; i < 12; ++i) {
        double v = (double)i;
        if (ring_push(&ring, v)) {
            pushed += v;
            printf("push %4.1f -> count=%llu\n", v, (unsigned long long)ring_count(&ring));
        } else {
            printf("push %4.1f -> FULL（丢弃）\n", v);
        }
    }
    double out = 0.0;
    int popped = 0;
    double pop_sum = 0.0;
    while (ring_pop(&ring, &out)) {
        pop_sum += out;
        popped++;
        printf("pop  %4.1f -> count=%llu\n", out, (unsigned long long)ring_count(&ring));
    }
    printf("pushed=%d(sum=%.1f) popped=%d(sum=%.1f) ring_empty=%d\n",
           (int)(RING_CAP + 4), pushed, popped, pop_sum, ring_count(&ring) == 0);

    printf("\n== 滑动窗口：窗口大小 4，流 10 个样本 ==\n");
    const double stream[] = {10.0, 12.0, 11.0, 15.0, 14.0, 18.0, 20.0, 17.0};
    const unsigned win = 4;
    double buf[4] = {0};
    unsigned used = 0, pos = 0;
    for (size_t i = 0; i < sizeof(stream) / sizeof(stream[0]); ++i) {
        buf[pos] = stream[i];
        pos = (pos + 1u) % win;
        if (used < win) used++;
        window_t w;
        window_reset(&w);
        for (unsigned k = 0; k < used; ++k) window_push(&w, buf[k]);
        printf("t=%zu x=%5.1f mean=%6.3f min=%5.1f max=%5.1f std=%6.3f\n",
               i, stream[i], window_mean(&w), w.min, w.max, window_std(&w));
    }
    return 0;
}
