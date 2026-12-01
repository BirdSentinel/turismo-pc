#include "lap_times.h"

extern int replay_mode;
extern int g_gtmain_saved_odometer_dist;
extern int g_gtmain_car0_finish_time;
extern int g_gtmain_car0_odometer;
extern int g_gtmain_replay_primary_buf;
extern char g_gtmain_replay_primary_lap_times[];
int crt_memcpy();

void commit_replay_times(void)
{
    if (replay_mode == 0) {
        g_gtmain_replay_primary_buf = g_gtmain_car0_finish_time;
        crt_memcpy((int)g_gtmain_replay_primary_lap_times, (int)g_gtmain_lap_times_ms, 0x190);
        g_gtmain_saved_odometer_dist = g_gtmain_car0_odometer;
    }
}
