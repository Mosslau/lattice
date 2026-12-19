/* main.c —— edge_can_monitor：车载 CAN 解码 → 滑窗特征 → INT8 异常打分 → 行程汇总
 *
 * ph16 project（C 语言嵌入式、车载与端侧 AI 基础阶段综合项目）
 * 用法：
 *   make          构建到 /tmp/ph16c-proj/edge_can_monitor
 *   make test     运行自测（退出码 0）
 *   make demo     运行合成行程流水线演示
 *   make clean    清理 /tmp 产物
 */
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "dbc.h"
#include "quant.h"
#include "ring.h"
#include "trip.h"

#define CHECK(c) do { if (!(c)) { printf("  FAIL line %d: %s\n", __LINE__, #c); return 1; } } while (0)

static int run_tests(void) {
    printf("== 自测 ==\n");

    /* 1) 环形缓冲 */
    ring_t r;
    ring_init(&r);
    CHECK(ring_count(&r) == 0);
    CHECK(!ring_pop(&r, NULL));
    for (int i = 0; i < 16; ++i) CHECK(ring_push(&r, (double)i));
    CHECK(!ring_push(&r, 99.0));
    window_stats_t st = ring_stats(&r);
    CHECK(st.count == 16);
    CHECK(fabs(st.mean - 7.5) < 1e-9);
    CHECK(st.min == 0.0 && st.max == 15.0);
    double v = 0;
    for (int i = 0; i < 8; ++i) {
        CHECK(ring_pop(&r, &v));
        CHECK(v == (double)i);
    }
    st = ring_stats(&r);
    CHECK(fabs(st.mean - 11.5) < 1e-9);
    printf("  [1] ring/window OK (mean=%.2f)\n", st.mean);

    /* 2) DBC 编解码 */
    uint8_t frame[8];
    CHECK(dbc_encode_speed(36.5, frame));
    double sp = 0;
    CHECK(dbc_decode_speed(0, MSG_SPEED_ID, frame, &sp));
    CHECK(fabs(sp - 36.5) < 1e-9);
    CHECK(!dbc_decode_speed(1, MSG_SPEED_ID, frame, &sp)); /* 同 ID 另一总线拒绝 */
    CHECK(!dbc_encode_speed(300.0, frame));                 /* 越界拒绝 */
    CHECK(dbc_encode_ign(true, frame));
    bool ign = false;
    CHECK(dbc_decode_ign(0, MSG_IGN_ID, frame, &ign));
    CHECK(ign);
    printf("  [2] dbc codec OK (speed=%.2f)\n", sp);

    /* 3) INT8 打分 */
    const double feat[FEAT_DIM] = {30.0, 8.0, 55.0, 3.5};
    int alert = 0;
    double score = quant_score(feat, &alert);
    CHECK(score > 0.0);
    CHECK(alert == 1);
    printf("  [3] quant score OK (score=%.4f alert=%d)\n", score, alert);

    /* 4) 行程 + DTC */
    trip_tracker_t tr;
    trip_init(&tr);
    trip_step(&tr, 0.0, 0.0, false, NULL);
    trip_step(&tr, 1.0, 0.0, true, NULL);
    trip_step(&tr, 2.0, 40.0, true, "P0301");
    trip_step(&tr, 3.0, 0.0, false, NULL);
    trip_step(&tr, 4.0, 0.0, false, "P0420"); /* 熄火状态 DTC 应被忽略 */
    trip_step(&tr, 5.0, 0.0, true, NULL);
    trip_step(&tr, 6.0, 10.0, true, NULL);
    trip_step(&tr, 7.0, 0.0, false, NULL);
    CHECK(tr.done_count == 2);
    CHECK(tr.done[0].id == 1 && tr.done[0].rapid_accel == 1);
    CHECK(strcmp(tr.done[0].dtc, "P0301") == 0);
    CHECK(tr.done[1].id == 2 && strcmp(tr.done[1].dtc, "P0420") != 0);
    printf("  [4] trip/dtc OK (trips=%d dtc1=%s)\n", tr.done_count, tr.done[0].dtc);

    printf("  ph16-c-project OK\n");
    return 0;
}

typedef struct {
    double speed;
    bool ignition;
    const char *dtc;
} script_t;

static int run_demo(void) {
    /* 1 Hz 合成剧本：两个行程 + 一次急加速 + 一次故障码 */
    static const script_t script[] = {
        {0.0, false, NULL}, {0.0, true, NULL}, {12.0, true, NULL},
        {40.0, true, NULL}, {42.0, true, NULL}, {40.0, true, "P0301"},
        {35.0, true, NULL}, {20.0, true, NULL}, {0.0, true, NULL},
        {0.0, false, NULL}, {0.0, false, "P0420"}, /* 熄火状态 DTC，忽略 */
        {0.0, true, NULL}, {8.0, true, NULL}, {25.0, true, NULL},
        {35.0, true, NULL}, {45.0, true, NULL}, {48.0, true, NULL},
        {42.0, true, NULL}, {20.0, true, NULL}, {0.0, true, NULL},
        {0.0, false, NULL},
    };
    const size_t n = sizeof(script) / sizeof(script[0]);

    printf("== edge_can_monitor demo：CAN 帧 → 解码 → 滑窗 → INT8 打分 → 行程 ==\n");
    ring_t ring;
    ring_init(&ring);
    trip_tracker_t tr;
    trip_init(&tr);
    int alerts = 0;
    double prev_speed = 0.0;

    for (size_t i = 0; i < n; ++i) {
        const script_t *s = &script[i];
        /* 1. 正向编码成 CAN 帧（真车/台架上的发送侧） */
        uint8_t speed_frame[8], ign_frame[8];
        if (!dbc_encode_speed(s->speed, speed_frame) || !dbc_encode_ign(s->ignition, ign_frame)) {
            printf("encode failed at i=%zu\n", i);
            return 1;
        }
        /* 2. 接收侧按 (bus, id) 解码（同一套代码同时吃合成帧与真实帧） */
        double speed = 0.0;
        bool ignition = false;
        if (!dbc_decode_speed(0, MSG_SPEED_ID, speed_frame, &speed)) return 1;
        if (!dbc_decode_ign(0, MSG_IGN_ID, ign_frame, &ignition)) return 1;
        if (!dbc_decode_speed(1, MSG_SPEED_ID, speed_frame, &speed) && i == 0) {
            /* 总线不匹配自然失败，这里只是演示过滤 */
        }

        trip_step(&tr, (double)i, speed, ignition, s->dtc);
        if (!ignition) {
            ring_init(&ring);
            prev_speed = 0.0;
        }
        if (ignition) {
            if (!ring_push(&ring, speed)) {
                /* 固定窗口：满了就丢旧值再入队（教学简化，保留最近 8 个） */
                double drop;
                ring_pop(&ring, &drop);
                ring_push(&ring, speed);
            }
            window_stats_t st = ring_stats(&ring);
            double feat[FEAT_DIM] = {
                st.mean, st.std, st.max, fabs(speed - prev_speed),
            };
            int alert = 0;
            double score = quant_score(feat, &alert);
            if (alert) alerts++;
            if (i < 13) {
                printf("t=%2zu ign=%d speed=%5.1f | win mean=%5.1f std=%4.1f max=%5.1f | score=%6.3f alert=%d\n",
                       i, (int)ignition, speed, st.mean, st.std, st.max, score, alert);
            }
        }
        prev_speed = speed;
        (void)ign_frame;
    }
    trip_finish(&tr, (double)n);
    printf("\n== 行程汇总 ==\n");
    for (int i = 0; i < tr.done_count; ++i) {
        const trip_t *t = &tr.done[i];
        printf("trip#%d  %.0f→%.0f s  里程=%.4f km  最高=%.1f km/h  急加速=%d  DTC=%s\n",
               t->id, t->start_t, t->end_t, t->distance_km, t->max_speed,
               t->rapid_accel, t->dtc[0] ? t->dtc : "(none)");
    }
    printf("alerts=%d\n", alerts);
    if (tr.done_count != 2) return 1;
    if (strcmp(tr.done[0].dtc, "P0301") != 0) return 1;
    if (alerts == 0) return 1;
    printf("ph16-c-project demo OK\n");
    return 0;
}

int main(int argc, char **argv) {
    const char *cmd = argc > 1 ? argv[1] : "demo";
    if (strcmp(cmd, "test") == 0) return run_tests();
    if (strcmp(cmd, "demo") == 0) return run_demo();
    printf("usage: %s [test|demo]\n", argv[0]);
    return 2;
}
