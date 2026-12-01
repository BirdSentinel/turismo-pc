/* Total time on the race HUD. */
#include "total_time.h"
#include "race_font.h"

void font_draw_mono_string(int, int, int, char *);
void font_set_face(int);
void font_set_tint(unsigned int);
int font_print_string(int, int, int, int);
extern char g_gtmain_hud_total_time_str[16];

#if defined(VERSION_US) || defined(VERSION_EU)
extern char total_time_label[];
#else
const char total_time_label[12] = "Total Time";
#endif

void draw_total_time(int ot, int x, int y)
{
    font_set_face(RACE_FONT_8);
    font_set_tint(0x4080);
    font_print_string(ot, x, y, (int)total_time_label);
    font_draw_mono_string(ot, x, y + 10, g_gtmain_hud_total_time_str);
}
