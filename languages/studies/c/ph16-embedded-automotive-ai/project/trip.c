/* trip.c —— 行程状态机与 DTC 关联（ph16 project） */
#include "trip.h"

static void begin(trip_tracker_t *tr, double t) {
    tr->running = true;
    tr->cur.id = tr->next_id++;
    tr->cur.start_t = t;
    tr->cur.end_t = t;
    tr->cur.distance_km = 0.0;
    tr->cur.max_speed = 0.0;
    tr->cur.rapid_accel = 0;
    tr->cur.dtc = "";
}

static void finish_cur(trip_tracker_t *tr, double t) {
    if (!tr->running) return;
    tr->cur.end_t = t;
    if (tr->done_count < 8) tr->done[tr->done_count++] = tr->cur;
    tr->running = false;
}

void trip_init(trip_tracker_t *tr) {
    tr->running = false;
    tr->next_id = 1;
    tr->done_count = 0;
    tr->cur = (trip_t){0};
    tr->prev_t = 0.0;
    tr->prev_speed = 0.0;
    tr->prev_ign = false;
    tr->have_prev = false;
}

void trip_step(trip_tracker_t *tr, double t, double speed_kmh, bool ignition, const char *dtc) {
    if (!tr->running && ignition) begin(tr, t);

    if (tr->running && tr->prev_ign && tr->have_prev) {
        double dt = t - tr->prev_t;
        if (dt > 0.0) {
            tr->cur.distance_km += 0.5 * (tr->prev_speed + speed_kmh) * (dt / 3600.0);
            double acc = ((speed_kmh - tr->prev_speed) / 3.6) / dt;
            if (acc > 3.0) tr->cur.rapid_accel++;
        }
    }
    if (tr->running) {
        if (speed_kmh > tr->cur.max_speed) tr->cur.max_speed = speed_kmh;
        if (dtc && *dtc && tr->cur.dtc[0] == '\0') tr->cur.dtc = dtc;
    }
    if (tr->running && !ignition) finish_cur(tr, t);

    tr->prev_t = t;
    tr->prev_speed = speed_kmh;
    tr->prev_ign = ignition;
    tr->have_prev = true;
}

void trip_finish(trip_tracker_t *tr, double t) {
    finish_cur(tr, t);
}
