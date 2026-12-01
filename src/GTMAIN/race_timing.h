#ifndef RACE_TIMING_H
#define RACE_TIMING_H

extern short gap_display_frames;
extern short distance_checkpoint_count;
extern short distance_checkpoints[];

void reset_race_time_displays(void);
#if defined(VERSION_US) || defined(VERSION_EU)
void hide_lap_checkpoint_time(void);
#endif

#endif
