/* Reset the race lap-time list and peak speed. */
#include "lap_times.h"

extern int replay_mode;

void reset_lap_times(void)
{
    int replay = replay_mode;
    g_gtmain_session_max_speed = 0;
    g_gtmain_recorded_lap_count = 0;
    if (replay == 0) {
        int i;
        for (i = 0; i < LAP_TIME_CAPACITY; i++) {
            g_gtmain_lap_times_ms[i] = -1;
        }
    }
}
