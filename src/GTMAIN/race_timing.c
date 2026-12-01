/* Race time display resets and distance checkpoints. */
#include "race_timing.h"

extern short lap_time_display_frames;

short gap_display_frames = 0;
short distance_checkpoint_count = 5;
short distance_checkpoints[5] = { 50, 100, 200, 400, 1000 };

void reset_race_time_displays(void)
{
    lap_time_display_frames = 0;
    gap_display_frames = 0;
}

#if defined(VERSION_US) || defined(VERSION_EU)
void hide_lap_checkpoint_time(void)
{
    lap_time_display_frames = 0;
}
#endif
