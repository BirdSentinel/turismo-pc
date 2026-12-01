/* License test checks: whether the car has passed, failed or is still running its test, and the
   race timing reset. */
extern int g_gtmain_race_clock_ticks;
extern int g_gtmain_gap_sector_times[8][6];
extern int g_gtmain_gap_sector_lap_prio[8];
extern int g_gtmain_gap_sector_write_cnt[8];
extern int g_gtmain_gap_sector_read_idx[8];

#include "car_physics.h"
#include "race_ctrl.h"

struct OfftrackWheelCar;
extern int frame_rate_mode;

int car_count_offtrack_wheels(struct OfftrackWheelCar *);
void car_corner_course_span(CarPhys *car, int *out_min, int *out_max);
void race_ctrl_abort(int);
void race_ctrl_finish(int);

int race_ctrl_check_car(CarPhys *car)
{
    int offtrack;
    int rear;
    int front;
    int vx;
    int vy;
    int vz;
    int swap;
    int speed;
    int bonus;

    if (g_gtmain_race_ctrl_state.state == RACE_CTRL_ABORTED) {
        return 0;
    }
    if (g_gtmain_race_ctrl_state.state == RACE_CTRL_FINISHED) {
        return 0;
    }

    offtrack = car_count_offtrack_wheels((struct OfftrackWheelCar *)car);
    if (offtrack == 4) {
        race_ctrl_abort((int)car);
        return 4;
    }
    if (car->impact > 0x400) {
        race_ctrl_abort((int)car);
        return 5;
    }
    switch (g_gtmain_race_ctrl_state.mode) {
    case 1:
        car_corner_course_span(car, &rear, &front);
        if (front > g_gtmain_race_ctrl_state.limit) {
            race_ctrl_abort((int)car);
            return 3;
        }
        if (g_gtmain_race_ctrl_state.state != RACE_CTRL_RUNNING) {
            g_gtmain_race_ctrl_state.state = RACE_CTRL_RUNNING;
        }
        if (g_gtmain_race_ctrl_state.target > rear) {
            return 0;
        }
        vx = -car->vel[0];
        vy = -car->vel[1];
        vz = -car->vel[2];
        if (vx < 0) vx = -vx;
        if (vy < 0) vy = -vy;
        if (vz < 0) vz = -vz;
        if (vx < vy) { swap = vx; vx = vy; vy = swap; }
        if (vx < vz) { swap = vx; vx = vz; vz = swap; }
        speed = vx + ((vy + vz) >> 2);
        if (speed >= 0x472) {
            return 0;
        }
        if (offtrack != 0) {
            race_ctrl_abort((int)car);
            return 4;
        }
#ifdef VERSION_EU
        if (frame_rate_mode == 1) {
            bonus = (speed * 20) / 0x472;
        } else {
            bonus = (speed * 40) / 0x472;
        }
        race_ctrl_finish((int)car);
        g_gtmain_race_ctrl_state.time = (bonus + g_gtmain_race_clock_ticks) - car->lap_start_time;
#else
        if (frame_rate_mode == 1) {
            bonus = (speed * 50) / 0x472;
        } else {
            bonus = (speed * 100) / 0x472;
        }
        race_ctrl_finish((int)car);
        g_gtmain_race_ctrl_state.time = (unsigned int)(bonus + g_gtmain_race_clock_ticks) / 3 - car->lap_start_time;
#endif
        return 1;
    case 2:
        if (g_gtmain_race_ctrl_state.state != RACE_CTRL_RUNNING) {
            g_gtmain_race_ctrl_state.state = RACE_CTRL_RUNNING;
        }
        if (car->next_gap_point != 1) {
            return 0;
        }
        race_ctrl_finish((int)car);
        return 1;
    case 3:
    case 4:
        if (g_gtmain_race_ctrl_state.state != RACE_CTRL_RUNNING) {
            g_gtmain_race_ctrl_state.state = RACE_CTRL_RUNNING;
        }
        if (car->lap <= g_gtmain_race_ctrl_state.target) {
            return 0;
        }
        race_ctrl_finish((int)car);
        return 1;
    default:
        return 0;
    }
}

void race_timing_reset(void)
{
    int i, j;
    g_gtmain_race_clock_ticks = 0;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 6; j++) {
#ifdef VERSION_EU
            g_gtmain_gap_sector_times[i][j] = 0x157529ff;
#else
            g_gtmain_gap_sector_times[i][j] = 0x405f7dfd;
#endif
        }
        g_gtmain_gap_sector_lap_prio[i] = -1;
        g_gtmain_gap_sector_write_cnt[i] = 0;
        g_gtmain_gap_sector_read_idx[i] = 0;
    }
}
