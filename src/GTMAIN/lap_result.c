#include "car_physics.h"
#include "total_time.h"
#include "lap_times.h"

extern char g_gtmain_lap_time_text_buf[];
extern int g_gtmain_race_lap_limit;
extern char g_gtmain_car_slots[];
extern int g_gtmain_p1_battle_finish_time;
extern int g_gtmain_p2_battle_finish_time;
extern int frame_rate;
void race_finish();
void update_total_record(int);
void update_fastest_lap(int);
void car_mark_finished();
int format_race_time();

short g_gtmain_lap_banner_style_idx = 0;
short lap_time_display_frames = 0;

void record_lap(int car, int lap, int race_time, int lap_time)
{
    CarSlot *entry;
    int finished;
    int fps;

    entry = &((CarSlot *)g_gtmain_car_slots)[car];
    /* kept: the plain form compiles differently; cause not established */
    car = *(short *)&g_gtmain_race_lap_limit;
    if (car == 0)
        car = 100;
    if (lap > car)
        return;

    finished = lap == *(short *)&g_gtmain_race_lap_limit;
    if (finished) {
        car_mark_finished(&entry->phys);
        entry->finish_time = race_time;
    }
    if ((unsigned int)((unsigned short)entry->driver - 1) < 2) {
        if (!finished) {
            format_race_time(g_gtmain_lap_time_text_buf, lap_time);
            fps = frame_rate;
            g_gtmain_lap_banner_style_idx = 0;
            lap_time_display_frames = fps * 3;
        } else {
            switch (entry->driver) {
            case 1:
                g_gtmain_p1_battle_finish_time = entry->finish_time;
                break;
            case 2:
                g_gtmain_p2_battle_finish_time = entry->finish_time;
                break;
            }
            race_finish();
            set_total_time(race_time);
            update_total_record(race_time);
        }
        add_lap_time(lap_time);
        update_fastest_lap(lap_time);
    }
}
