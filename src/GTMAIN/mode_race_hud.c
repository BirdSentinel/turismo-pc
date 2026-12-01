/* Race HUD of the current game mode: replay label, transmission choice, the mode's own display. */
#include "game_mode.h"

extern signed char g_gtmain_prestart_gear_select;
extern int g_gtmain_active_event_kind;
int time_attack_draw();
void draw_license_overlay();
void draw_race_gap_banner(void);
void draw_transmission_choice_boxes();
void championship_draw();
void speed_test_draw();
int arcade_draw();
#if defined(VERSION_US) || defined(VERSION_EU)
extern int g_gtmain_ot_cur_prio2_hud;
void draw_start_countdown();
#endif
#ifdef VERSION_US
void draw_replay_label_us();
#elif defined(VERSION_EU)
void draw_replay_label_eu();
#else
void draw_replay_label();
#endif

void draw_mode_race_hud(void)
{
    int choosing;
    unsigned char mode;

#ifdef VERSION_US
    draw_replay_label_us();
#elif defined(VERSION_EU)
    draw_replay_label_eu();
#else
    draw_replay_label();
#endif
    choosing = g_gtmain_prestart_gear_select;
    if (choosing != 0) {
        draw_transmission_choice_boxes();
    }
    mode = *(unsigned char *)&g_gtmain_active_event_kind;
    switch (mode) {
    case GAME_MODE_ARCADE:
        arcade_draw();
        break;
    case GAME_MODE_TIME_TRIAL:
        time_attack_draw();
        break;
    case GAME_MODE_CHAMPIONSHIP:
        championship_draw();
        break;
    case GAME_MODE_LICENSE:
        draw_license_overlay();
        break;
    case GAME_MODE_SPECIAL_EVENT:
        speed_test_draw();
        break;
    case GAME_MODE_2P_BATTLE:
        draw_race_gap_banner();
#if defined(VERSION_US) || defined(VERSION_EU)
        draw_start_countdown(g_gtmain_ot_cur_prio2_hud, 0x6e);
#endif
        break;
    }
}
