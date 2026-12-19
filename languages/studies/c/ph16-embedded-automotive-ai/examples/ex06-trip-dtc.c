/* ex06-trip-dtc.c —— 点火/熄火行程状态机与 DTC 关联（ph16 示例 6，已在本环境实测）
 *
 * 编译运行：
 *   cc -Wall -Wextra -std=c11 ex06-trip-dtc.c -o /tmp/ph16c-ex06 && /tmp/ph16c-ex06
 *
 * 教学点：
 *   ① 行程按点火信号切分：ON→OFF 结束一段行程，每次开始分配 trip_id；
 *   ② 速度积分求里程（梯形法）；急加速 = dv/dt 超过阈值且持续一个采样周期；
 *   ③ DTC 事件归属到当前活跃行程；熄火状态下收到的 DTC 不归属任何行程；
 *   ④ 纯状态机 + 固定数组，无动态内存，适合端侧常驻任务。
 */
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    double t;
    double speed_kmh;
    bool ignition;
    const char *dtc; /* NULL 表示无 DTC 事件 */
} sample_t;

typedef struct {
    int trip_id;
    double start_t;
    double end_t;
    double distance_km;
    double max_speed;
    int rapid_accel;
    char dtc[64];
} trip_t;

typedef struct {
    bool running;
    int next_id;
    trip_t cur;
    trip_t done[8];
    int done_count;
} tracker_t;

static void trip_begin(tracker_t *tr, double t) {
    tr->running = true;
    tr->cur = (trip_t){0};
    tr->cur.trip_id = tr->next_id++;
    tr->cur.start_t = t;
}

static void trip_end(tracker_t *tr, double t) {
    if (!tr->running) return;
    tr->cur.end_t = t;
    if (tr->done_count < 8) tr->done[tr->done_count++] = tr->cur;
    tr->running = false;
}

static void trip_add_dtc(trip_t *trip, const char *code) {
    if (!code || !*code) return;
    if (trip->dtc[0] == '\0') {
        snprintf(trip->dtc, sizeof trip->dtc, "%s", code);
    } else if (strstr(trip->dtc, code) == NULL) {
        size_t n = strlen(trip->dtc);
        snprintf(trip->dtc + n, sizeof trip->dtc - n, ",%s", code);
    }
}

static void tracker_step(tracker_t *tr, const sample_t *prev, const sample_t *s) {
    if (!prev) {
        if (s->ignition) trip_begin(tr, s->t);
        return;
    }
    if (!prev->ignition && s->ignition) {
        trip_begin(tr, s->t);
    } else if (prev->ignition && !s->ignition) {
        trip_end(tr, s->t);
    }

    if (tr->running) {
        double dt = s->t - prev->t;
        if (dt > 0.0 && prev->ignition) {
            /* 梯形积分：km/h * h -> km */
            double avg_kmh = 0.5 * (prev->speed_kmh + s->speed_kmh);
            tr->cur.distance_km += avg_kmh * (dt / 3600.0);
            /* 加速度 m/s^2 */
            double acc = ((s->speed_kmh - prev->speed_kmh) / 3.6) / dt;
            if (acc > 3.0) tr->cur.rapid_accel++;
            if (s->speed_kmh > tr->cur.max_speed) tr->cur.max_speed = s->speed_kmh;
        }
        if (s->dtc && *s->dtc) trip_add_dtc(&tr->cur, s->dtc);
    } else if (s->dtc && *s->dtc) {
        printf("  [忽略] t=%.1f 熄火状态下的 DTC %s 不归属任何行程\n", s->t, s->dtc);
    }
}

int main(void) {
    /* 10 Hz 采样，简化为 2 秒一个点；两个行程 */
    const sample_t samples[] = {
        {0.0, 0.0, false, NULL},
        {2.0, 0.0, true, NULL},                       /* trip1 开始 */
        {4.0, 8.0, true, NULL},
        {6.0, 40.0, true, NULL},                      /* 急加速 */
        {8.0, 32.0, true, "P0301"},
        {10.0, 32.0, true, NULL},
        {12.0, 28.0, true, NULL},
        {14.0, 0.0, true, NULL},
        {16.0, 0.0, false, NULL},                     /* trip1 结束 */
        {18.0, 0.0, false, "P0420"},                  /* 熄火状态 DTC：忽略 */
        {20.0, 0.0, true, NULL},                      /* trip2 开始 */
        {22.0, 12.0, true, NULL},
        {24.0, 40.0, true, NULL},                     /* 急加速 */
        {26.0, 45.0, true, "P0301"},
        {28.0, 45.0, true, NULL},
        {30.0, 0.0, false, NULL},                     /* trip2 结束 */
    };
    const size_t n = sizeof(samples) / sizeof(samples[0]);

    tracker_t tr = {0};
    tr.next_id = 1;
    for (size_t i = 0; i < n; ++i) {
        const sample_t *prev = i == 0 ? NULL : &samples[i - 1];
        tracker_step(&tr, prev, &samples[i]);
        if (i == 0 && samples[i].ignition) {
            /* 首帧就是 ON 的边界情况 */
        }
    }
    if (tr.running) trip_end(&tr, samples[n - 1].t);

    printf("== 行程汇总（共 %d 段）==\n", tr.done_count);
    for (int i = 0; i < tr.done_count; ++i) {
        const trip_t *t = &tr.done[i];
        printf("trip#%d  %.1f→%.1f s  里程=%.4f km  最高=%.1f km/h  急加速=%d  DTC=%s\n",
               t->trip_id, t->start_t, t->end_t, t->distance_km, t->max_speed,
               t->rapid_accel, t->dtc[0] ? t->dtc : "(none)");
    }

    int ok = tr.done_count == 2;
    ok = ok && tr.done[0].trip_id == 1 && tr.done[1].trip_id == 2;
    ok = ok && strcmp(tr.done[0].dtc, "P0301") == 0;
    ok = ok && tr.done[1].rapid_accel == 1;
    printf("验证: trip_count=%d dtc1=%s rapid_accel2=%d -> %s\n",
           tr.done_count, tr.done[0].dtc, tr.done[1].rapid_accel,
           ok ? "OK" : "FAIL");
    return ok ? 0 : 1;
}
