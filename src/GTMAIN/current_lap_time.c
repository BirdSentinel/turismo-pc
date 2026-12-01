/* Update the live time in the current lap's slot. */
#include "lap_times.h"

extern int replay_mode;

void set_current_lap_time(int time_ms)
{
    int replay = replay_mode;
    int idx = g_gtmain_recorded_lap_count;

    if (replay == 0 && idx < LAP_TIME_CAPACITY) {
        g_gtmain_lap_times_ms[idx] = time_ms;
    }
}
