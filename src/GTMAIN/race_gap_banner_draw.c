#include "race_timing.h"

extern char gap_text[];
void draw_split_time_delta(char *);

void draw_race_gap_banner(void)
{
    if (gap_display_frames) {
        draw_split_time_delta(gap_text);
    }
}
