/* The VS screen's START/EXIT choice under player 1's panel (Japan). */
#if !defined(VERSION_US) && !defined(VERSION_EU)
#include "menu_box.h"
#include "vs_screen.h"

extern const char g_exit_str[];
extern struct MenuBox g_gtmenu_vs_start_exit_boxes_jp[];
extern struct MenuBox g_gtmenu_vs_exit_box_jp[];
void draw_choice_pair();

void draw_start_choice(VsState *vs, int player, int ot)
{
    if (player == 0) {
        draw_choice_pair(vs, vs->button[0], ot, g_gtmenu_vs_start_exit_boxes_jp, g_gtmenu_vs_exit_box_jp,
                      "START", g_exit_str, vs->frame);
    }
}
#endif
