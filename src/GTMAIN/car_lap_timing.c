/* Lap timing: a car's lap-line, gap-point and distance-checkpoint crossings, and the
   per-gap-point table of crossing times of the cars on the leading lap. */

#include "game_mode.h"
#include "car_physics.h"
#include "course_data.h"
#include "race_ctrl.h"
#include "race_setup.h"
#include "race_timing.h"
#include "track_node.h"

extern int g_gtmain_gap_sector_lap_prio[8], g_gtmain_gap_sector_write_cnt[8], g_gtmain_gap_sector_read_idx[8];
extern int g_gtmain_gap_sector_times[8][6], g_gtmain_gap_sector_car_ids[8][6];
void race_on_sector_delta_noop();

void race_record_gap_crossing(CarPhys *car, int lap, int gap, unsigned int time, int delta, int car_id)
{
    int pos, i;

    if (g_gtmain_gap_sector_lap_prio[gap] < lap) {
        g_gtmain_gap_sector_lap_prio[gap] = lap;
        g_gtmain_gap_sector_write_cnt[gap] = 1;
        g_gtmain_gap_sector_read_idx[gap] = 0;
        g_gtmain_gap_sector_times[gap][0] = time;
        g_gtmain_gap_sector_car_ids[gap][0] = car_id;
    } else if (lap == g_gtmain_gap_sector_lap_prio[gap]) {
        if (g_gtmain_gap_sector_write_cnt[gap] == g_gtmain_gap_sector_read_idx[gap]) {
            pos = g_gtmain_gap_sector_write_cnt[gap];
        } else {
            for (i = g_gtmain_gap_sector_write_cnt[gap]; g_gtmain_gap_sector_read_idx[gap] < (pos = i); i = pos) {
                if (time >= (unsigned int)g_gtmain_gap_sector_times[gap][i - 1])
                    break;
                pos = i - 1;
            }
            for (i = g_gtmain_gap_sector_write_cnt[gap]; i > pos; --i)
                g_gtmain_gap_sector_times[gap][i] = g_gtmain_gap_sector_times[gap][i - 1];
        }
        g_gtmain_gap_sector_times[gap][pos] = time;
        g_gtmain_gap_sector_car_ids[gap][pos] = car_id;
        ++g_gtmain_gap_sector_write_cnt[gap];
#if !defined(VERSION_US) && !defined(VERSION_EU)
    } else {
        race_on_sector_delta_noop(car_id, g_gtmain_gap_sector_lap_prio[gap] - lap);
#endif
    }
}

extern unsigned char g_gtmain_lap_record_enable;
extern unsigned char g_gtmain_distance_checkpoint_enable;
extern int g_gtmain_race_clock_ticks;
extern int frame_rate_mode;
extern struct TrackNodes *g_gtmain_track_nodes_ptr;
extern unsigned char g_gtmain_active_event_kind;
void record_distance_checkpoint();
void record_lap();
void race_ctrl_record_split_time();
void race_ctrl_record_lap_time();
void race_ctrl_record_target_time();
#if !defined(VERSION_US) && !defined(VERSION_EU)
void race_on_lap_split_noop();
#endif

/* Times the car's crossings between course distance prev_dist and car->course_dist;
   returns 1 while the car runs backwards. flags_3a bit 1: behind the lap line after
   crossing it backwards. */
int car_update_lap_and_splits(CarPhys *car, int prev_dist, int car_id)
{
    unsigned short event_kind;
    int lap_len;
    int lap_idx;
    int backwards;

    event_kind = g_gtmain_active_event_kind;
    if (event_kind != GAME_MODE_LICENSE || g_gtmain_race_ctrl_state.mode != event_kind) {
        lap_len = g_gtmain_track_nodes_ptr->length;
    } else {
        lap_len = 0x7c0000;
    }
    if (car->lap == 0) {
        lap_idx = 0;
    } else {
        lap_idx = car->lap - 1;
    }
    if (car->course_dist >= prev_dist) {
        if (prev_dist + lap_len / 2 < car->course_dist) {
            backwards = 1;
            car->flags_3a |= 2;
        } else {
            int cp;
            backwards = 0;
            if (g_gtmain_distance_checkpoint_enable != 0 && car->next_checkpoint < distance_checkpoint_count) {
                int cp1 = distance_checkpoints[car->next_checkpoint] << 16;
                if ((car->flags_3a & 2) == 0 && prev_dist < cp1 && car->course_dist >= cp1) {
#if defined(VERSION_EU)
                    int span = car->course_dist - prev_dist;
                    int d = cp1 - prev_dist;
                    if (frame_rate_mode == 1) {
                        d = (d * 20) / span;
                    } else {
                        d = (d * 40) / span;
                    }
                    record_distance_checkpoint(car_id, car->next_checkpoint,
                        d + g_gtmain_race_clock_ticks - car->lap_start_time);
#else
                    int d = cp1 - prev_dist;
                    int span = car->course_dist - prev_dist;
                    if (frame_rate_mode == 1) {
                        d = (d * 50) / span;
                    } else {
                        d = (d * 100) / span;
                    }
                    record_distance_checkpoint(car_id, car->next_checkpoint,
                        (d + (unsigned int)g_gtmain_race_clock_ticks) / 3 - car->lap_start_time);
#endif
                    car->next_checkpoint += 1;
                }
            }
            cp = g_gtmain_course_data_ptr->gap_points[car->next_gap_point];
            if ((car->flags_3a & 2) == 0 && prev_dist < cp && car->course_dist >= cp) {
                if (car->finished == 0) {
                    int d = cp - prev_dist;
                    int span = car->course_dist - prev_dist;
                    int time, delta;
#if defined(VERSION_EU)
                    if (frame_rate_mode == 1) {
                        d = (d * 20) / span;
                    } else {
                        d = (d * 40) / span;
                    }
                    time = d + g_gtmain_race_clock_ticks;
                    delta = time - car->lap_start_time;
#else
                    if (frame_rate_mode == 1) {
                        d = (d * 50) / span;
                    } else {
                        d = (d * 100) / span;
                    }
                    time = (d + g_gtmain_race_clock_ticks) / 3;
                    delta = (d + (unsigned int)g_gtmain_race_clock_ticks) / 3 - car->lap_start_time;
#endif
                    if (g_gtmain_race_setup_block.gap_record_enable != 0) {
                        race_record_gap_crossing(car, lap_idx, car->next_gap_point, time, delta, car_id);
                    }
#if !defined(VERSION_US) && !defined(VERSION_EU)
                    if (car->f7ab == 0 && g_gtmain_lap_record_enable != 0) {
                        race_on_lap_split_noop(car_id, car->lap, car->next_gap_point, time, delta);
                    }
#endif
                    if (g_gtmain_active_event_kind == GAME_MODE_LICENSE) {
                        race_ctrl_record_split_time(delta);
                    }
                }
                car->next_gap_point += 1;
            }
        }
    } else if (lap_len / 2 + car->course_dist < prev_dist) {
        backwards = 0;
        if (car->flags_3a & 2) {
            car->flags_3a &= ~2;
            if (car->lap == 0) {
                car->lap += 1;
            }
        } else {
            if (car->lap == 0) {
                car->lap += 1;
            } else {
                int d = lap_len - prev_dist;
                int span = d + car->course_dist;
#if defined(VERSION_EU)
                if (frame_rate_mode == 1) {
                    d = (d * 20) / span;
                } else {
                    d = (d * 40) / span;
                }
#else
                if (frame_rate_mode == 1) {
                    d = (d * 50) / span;
                } else {
                    d = (d * 100) / span;
                }
#endif
                if (car->finished == 0) {
                    int time, delta;
                    time = d;
                    time += g_gtmain_race_clock_ticks;
#if !defined(VERSION_EU)
                    time /= 3;
#endif
                    delta = time - car->lap_start_time;
                    car->lap_start_time = time;
                    if (g_gtmain_race_setup_block.gap_record_enable != 0) {
                        race_record_gap_crossing(car, lap_idx, car->next_gap_point, time, delta, car_id);
                    }
                    if (g_gtmain_lap_record_enable != 0) {
                        record_lap(car_id, car->lap, time, delta);
                    }
                    if (g_gtmain_active_event_kind == GAME_MODE_LICENSE) {
                        race_ctrl_record_lap_time(delta);
                        race_ctrl_record_target_time(car->lap, time);
                    }
                }
                car->next_gap_point = 0;
                car->lap += 1;
                if (car->lap > 10000) {
                    car->lap = 10000;
                }
            }
        }
    } else {
        backwards = 1;
    }
    return backwards;
}
