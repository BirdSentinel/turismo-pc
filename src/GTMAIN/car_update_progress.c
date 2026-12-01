#include "race_ctrl.h"
#include "car_physics.h"

extern short start_countdown_seconds;
extern int g_gtmain_active_event_kind;
int course_distance();
void car_update_pit_state();
int car_update_lap_and_splits();
int oval_track_distance();
void car_set_notice();

/* For one car: its course distance from its position, then once the start
   countdown is over its laps and splits, speed notices and pit state. */
void car_update_progress(CarPhys *car, int index)
{
    unsigned short kind;
    int prev_dist;
    int pos[4];
    int lap_state;
    short countdown;
    int fwd;
    int side;
    long long fwd_sq, f6c0_sq;
    int speed_sq, above;
    int high;
    int notice;
    int timer;
    unsigned char flags;

    kind = *(unsigned char *)&g_gtmain_active_event_kind;
    prev_dist = car->course_dist;
    if (kind != 4 || g_gtmain_race_ctrl_state.mode != kind) {
        pos[0] = car->pos[0] << 4;
        pos[1] = car->pos[2] << 4;
        pos[2] = car->pos[1] << 4;
        car->course_dist = course_distance(car->course_sector, (int)&pos);
    } else {
        car->course_dist = oval_track_distance(car->pos);
    }
    countdown = start_countdown_seconds;
    if (countdown == 0) {
        lap_state = car_update_lap_and_splits(car, prev_dist, index);
        if (lap_state == 1) {
            fwd = car->fwd_speed;
            fwd_sq = (long long)fwd * fwd;
            car->flags_3a |= 1;
            if (fwd_sq < 0) fwd_sq += 4095;
            fwd_sq >>= 12;
            side = car->side_speed;
            f6c0_sq = (long long)side * side;
            if (f6c0_sq < 0) f6c0_sq += 4095;
            f6c0_sq >>= 12;
            speed_sq = (int)f6c0_sq + (int)fwd_sq;
            high = 0x1ee0;
            above = speed_sq > high;
            if (above) {
                flags = car->collision_flags;
                if (flags == 0) {
                    notice = 1;
                    timer = 0;
                    car_set_notice(car, notice, timer);
                }
            } else if ((unsigned char)(speed_sq < 0xb1d) != 0) {
                notice = 0;
                timer = 0;
                car_set_notice(car, notice, timer);
            }
        } else {
            notice = 0;
            flags = car->flags_3a;
            timer = 0;
            car->flags_3a = (char)(flags & 0xfe);
            car_set_notice(car, notice, timer);
        }
        car_update_pit_state(car, car->course_dist, prev_dist);
    }
}
