/* trip.h —— 行程状态机与 DTC 关联（ph16 project） */
#ifndef PH16_TRIP_H
#define PH16_TRIP_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    int id;
    double start_t;
    double end_t;
    double distance_km;
    double max_speed;
    int rapid_accel;
    const char *dtc;
} trip_t;

typedef struct {
    bool running;
    int next_id;
    trip_t cur;
    trip_t done[8];
    int done_count;
    double prev_t;
    double prev_speed;
    bool prev_ign;
    bool have_prev;
} trip_tracker_t;

void trip_init(trip_tracker_t *tr);
void trip_step(trip_tracker_t *tr, double t, double speed_kmh, bool ignition, const char *dtc);
void trip_finish(trip_tracker_t *tr, double t);

#endif
