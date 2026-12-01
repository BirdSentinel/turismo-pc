/* Draws the lap time banner's text on the race HUD. */
#include "race_font.h"

extern int g_gtmain_ot_cur_prio2_hud;
void font_printf(int, int, int, char *, ...);
void font_set_face(int);
void font_set_tint(unsigned int);

void draw_lap_record_banner(int style, char *text)
{
    int ot;

    ot = g_gtmain_ot_cur_prio2_hud;
    font_set_tint(0x80);
#if !defined(VERSION_US) && !defined(VERSION_EU)
    font_set_face(RACE_FONT_8);
    font_printf(ot, 0x60, 0x44, "Lap ");
#endif
    font_set_face(RACE_FONT_12);
    font_printf(ot, 0x78, 0x42, text);
}
