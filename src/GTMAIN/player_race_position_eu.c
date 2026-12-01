#ifdef VERSION_EU
/* Player's race position box, left out in time trial and in the championship's test run. */
#include "game_mode.h"

short g_gtmain_eu_hud_pos_rects[12] = { 64, 8, 98, 32, 64, 8, 98, 32, 64, 4, 98, 28 };
extern int g_gtmain_active_event_kind;
extern int g_gtmain_active_stage_phase;
void draw_race_position();

void draw_player_race_position_eu(int ot, int car)
{
    unsigned char mode;

    mode = *(unsigned char *)&g_gtmain_active_event_kind;
    if (mode != GAME_MODE_TIME_TRIAL && (mode != GAME_MODE_CHAMPIONSHIP || *(unsigned char *)&g_gtmain_active_stage_phase != 2)) {
        draw_race_position(ot, 0x40, 8, (int)g_gtmain_eu_hud_pos_rects, car);
    }
}
#endif

#ifdef VERSION_EU
asm("\t.globl g_gtmain_eu_split_p1_pos_rect\ng_gtmain_eu_split_p1_pos_rect = g_gtmain_eu_hud_pos_rects + 8\n"
    "\t.globl g_gtmain_eu_split_p2_pos_rect\ng_gtmain_eu_split_p2_pos_rect = g_gtmain_eu_hud_pos_rects + 16\n");
#endif
