/* The VS screen's two player panels, drawn each frame. */
#include "vs_screen.h"

void vs_draw_player(VsState *, int, int);
void menu_font_select();
void menu_font_set_color();

void vs_draw_players(VsState *vs, int ot)
{
    menu_font_set_color(0x808080);
    menu_font_select(0);
    vs_draw_player(vs, 0, ot);
    vs_draw_player(vs, 1, ot);
    vs->frame += 1;
}
