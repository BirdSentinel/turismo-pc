#ifdef VERSION_US
/* Player's race position box, left out in time trial and in the championship's test run. */
#include "game_mode.h"

short k_gtmain_us_hud_pos_rects[12] = { 64, 16, 98, 40, 64, 16, 98, 40, 64, 4, 98, 28 };
extern int g_gtmain_active_event_kind;
extern int g_gtmain_active_stage_phase;
void draw_race_position();

void draw_player_race_position_us(int ot, int car)
{
    unsigned char mode;

    mode = *(unsigned char *)&g_gtmain_active_event_kind;
    if (mode != GAME_MODE_TIME_TRIAL && (mode != GAME_MODE_CHAMPIONSHIP || *(unsigned char *)&g_gtmain_active_stage_phase != 2)) {
        draw_race_position(ot, 0x40, 0x10, (int)k_gtmain_us_hud_pos_rects, car);
    }
}
#endif

#ifdef VERSION_US
asm("\t.globl k_gtmain_us_split_hud_p2_pos_rect\nk_gtmain_us_split_hud_p2_pos_rect = k_gtmain_us_hud_pos_rects + 8\n"
    "\t.globl k_gtmain_us_split_hud_p1_pos_rect\nk_gtmain_us_split_hud_p1_pos_rect = k_gtmain_us_hud_pos_rects + 16\n");
#endif
