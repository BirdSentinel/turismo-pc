/* The record total time on the race HUD. */
#include "race_font.h"

extern char g_gtmain_hud_total_record_str[];
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_str_hud_total_record[];
#endif
void font_draw_mono_string();
int font_set_face();
int font_set_tint();
int font_print_string();

void draw_total_record(int ot, int x, int y)
{
    font_set_face(RACE_FONT_8);
    font_set_tint(0x4080);
#if defined(VERSION_US) || defined(VERSION_EU)
    font_print_string(ot, x, y, g_gtmain_str_hud_total_record);
#else
    font_print_string(ot, x, y, "Total Record");
#endif
    font_draw_mono_string(ot, x, y + 0xa, g_gtmain_hud_total_record_str);
}
