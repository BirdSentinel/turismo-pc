/* The fastest lap on the race HUD. */
#include "race_font.h"

extern char g_gtmain_hud_fastest_lap_str[];
int font_draw_mono_string();
int font_set_face();
int font_set_tint();
int font_print_string();

#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_hud_fastest_lap[];
#endif

void draw_fastest_lap(int ot, int x, int y)
{
    font_set_face(RACE_FONT_8);
    font_set_tint(0x4080);
#if defined(VERSION_US) || defined(VERSION_EU)
    font_print_string(ot, x, y, g_gtmain_str_hud_fastest_lap);
#else
    font_print_string(ot, x, y, "Fastest Lap");
#endif
    font_draw_mono_string(ot, x, y + 0xa, g_gtmain_hud_fastest_lap_str);
}
