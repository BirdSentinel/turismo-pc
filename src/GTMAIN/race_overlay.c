#include "pause_menu.h"

extern int g_gtmain_ot_cur_prio2_hud;
extern int g_gtmain_p1_camera_hud_hide;
extern int g_gtmain_back_buffer_idx;
void draw_replay_start_captions();
void draw_mode_race_hud();
void *gtmain_add_draw_area();

void draw_race_overlay(int player)
{
    int f8;
    int y;

    f8 = *(short *)((int)&g_gtmain_p1_camera_hud_hide + player * 256 + player * 16 + player * 4);
    if (f8 == 0) {
        draw_mode_race_hud();
    } else {
        draw_replay_start_captions();
    }
    draw_pause_menu();
    y = 0 - (unsigned char)(g_gtmain_back_buffer_idx != 0) & 0xf0;
    if (player != 0) {
        y ^= 0xf0;
    }
    gtmain_add_draw_area(g_gtmain_ot_cur_prio2_hud, y << 11, y << 10, (y + 239) << 10 | 319);
}
