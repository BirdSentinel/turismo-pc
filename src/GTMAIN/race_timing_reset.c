#include "total_time.h"
#include "lap_times.h"
#include "race_timing.h"

void reset_fastest_lap();
void choice_box_reset();
void reset_total_record();
void reset_race_timing_state(void)
{
    reset_total_time();
    reset_lap_times();
    reset_total_record();
    reset_fastest_lap();
    choice_box_reset();
    reset_race_time_displays();
}
