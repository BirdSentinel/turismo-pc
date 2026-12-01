/* Append a time to the race lap-time list. */
#include "lap_times.h"

void add_lap_time(int time_ms)
{
    int count = g_gtmain_recorded_lap_count;
    if (count < LAP_TIME_CAPACITY) {
        g_gtmain_lap_times_ms[count++] = time_ms;
    }
    g_gtmain_recorded_lap_count = count;
}
