/* Lap time list on the race HUD. */
#include "lap_times.h"
#include "lap_time_list.h"

extern int g_gtmain_race_lap_limit;
int font_draw_mono_string();
int font_set_face();
int font_set_tint();
int font_print_string();
int format_race_time();

void draw_lap_time_list(int ot, int x, int y)
{
    int count;
    int start;
    int i;
    char text[32];
    int time_ms;
#if defined(VERSION_US) || defined(VERSION_EU)
    extern char g_gtmain_str_hud_lap_time[];
#endif

    font_set_face(1);
    font_set_tint(0x4080);
#if defined(VERSION_US) || defined(VERSION_EU)
    font_print_string(ot, x, y, g_gtmain_str_hud_lap_time);
#else
    font_print_string(ot, x, y, "Lap Time");
#endif
    count = *(short *)&g_gtmain_race_lap_limit;
    start = g_gtmain_recorded_lap_count;
    if (count == 0)
        count = 100;
    if (start >= count)
        start = count - 1;
    start -= 2;
    if (start < 0)
        start = 0;
    if (count >= 3)
        count = 3;
    for (i = 0; i < count; i++) {
        time_ms = g_gtmain_lap_times_ms[start + i];
        format_race_time(text, time_ms);
        y += 10;
        font_draw_mono_string(ot, x, y, text);
    }
}
