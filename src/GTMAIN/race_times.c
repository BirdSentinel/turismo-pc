#include "total_time.h"
#include "lap_time_list.h"

void draw_total_record();
void draw_fastest_lap();

void draw_race_times(int ot)
{
#ifdef VERSION_EU
    draw_total_time(ot, 0x10, 0x28);
    draw_lap_time_list(ot, 0x10, 0x3e);
    draw_total_record(ot, 0xe0, 0x08);
    draw_fastest_lap(ot, 0xe0, 0x1e);
#else
    draw_total_time(ot, 0x10, 0x30);
    draw_lap_time_list(ot, 0x10, 0x46);
    draw_total_record(ot, 0xe0, 0x10);
    draw_fastest_lap(ot, 0xe0, 0x26);
#endif
}
