#include "total_time.h"
#include "lap_times.h"
#include "race_timing.h"

extern short lap_time_display_frames;
extern int g_gtmain_race_clock_ticks;
extern short g_gtmain_race_lap_limit;
extern short g_gtmain_finish_phase;
extern short g_gtmain_car0_lap_count;
extern char g_gtmain_car_slots[];

typedef struct {
    char before_speed_padding[76];
    short f4c;
    char before_lap_start_padding[6];
    int f54;
} TimeRecord;

void update_race_timers(void)
{
    TimeRecord *record = (TimeRecord *)g_gtmain_car_slots;
    int count = g_gtmain_car0_lap_count;
    int limit = g_gtmain_race_lap_limit;

    if (count != 0)
        --count;
    if (limit == 0)
        limit = 100;
    if (count < limit) {
#ifdef VERSION_EU
        set_total_time(g_gtmain_race_clock_ticks);
        set_current_lap_time(g_gtmain_race_clock_ticks - record->f54);
#else
        set_total_time((unsigned int)g_gtmain_race_clock_ticks / 3);
        set_current_lap_time((unsigned int)g_gtmain_race_clock_ticks / 3 - record->f54);
#endif
    }
    if (g_gtmain_finish_phase == 0) {
        int value = record->f4c;
        if (g_gtmain_session_max_speed < value)
            g_gtmain_session_max_speed = value;
    }
    if (lap_time_display_frames != 0)
        --lap_time_display_frames;
    if (gap_display_frames != 0)
        --gap_display_frames;
}
