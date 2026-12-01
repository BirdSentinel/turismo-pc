#include "pause_menu.h"
#include "player_pad.h"

#ifdef VERSION_EU
extern char g_gtmain_eu_pause_selected_idx;
extern char g_gtmain_eu_pause_item_count;
#else
extern char g_gtmain_pause_selected_idx;
extern char g_gtmain_pause_item_count;
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
extern unsigned char *g_gtmain_pause_active_list_ptr;
#else
extern char **g_gtmain_pause_active_list_ptr;
#endif
extern int replay_mode;
extern int g_gtmain_session_exit_code;
extern char g_gtmain_pause_active;
int play_race_sfx();

extern PlayerPad g_gtmain_p1_pad_state;
#if defined(VERSION_US) || defined(VERSION_EU)
extern char g_gtmain_p2_pad_state[];
extern unsigned char g_gtmain_ghost_visibility_flag;
extern int g_gtmain_us_active_event_kind;
#ifdef VERSION_EU
int pause_check_pads_eu(void);
#else
int pause_check_pads_us(void);
#endif
#endif
void update_pause_menu(void)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    unsigned short v1;
    int v3;
    int v4;
    unsigned int v5;
    int v7;
    int v8;
    int v9;
    unsigned short x;
    int v10;
    unsigned short primaryMask, secondaryMask;

    PlayerPad *pad;
    PlayerPad *secondary_controller;

#ifdef VERSION_EU
    pause_check_pads_eu();
#else
    pause_check_pads_us();
#endif
    pad = &g_gtmain_p1_pad_state;
    secondary_controller = (PlayerPad *)g_gtmain_p2_pad_state;
    v5 = g_gtmain_p1_pad_state.raw.trig;
    x = ((PlayerPad *)g_gtmain_p2_pad_state)->raw.trig;
    if (*(unsigned char *)&g_gtmain_us_active_event_kind != 2) {
        x = 0;
    }
    v1 = v5 | x;
    if ((v1 & 1) != 0) {
        g_gtmain_ghost_visibility_flag = g_gtmain_ghost_visibility_flag == 0;
    }
    if ((v1 & 8) != 0) {
        if (replay_mode == 1) {
            *(char *)&g_gtmain_session_exit_code = 4;
        }
        g_gtmain_pause_active = g_gtmain_pause_active == 0;
        play_race_sfx(2);
        return;
    }
    v4 = g_gtmain_pause_active;
    if (v4 == 0) {
        return;
    }
    primaryMask = pad->raw.trig | pad->raw.rep;
    secondaryMask = secondary_controller->raw.trig | secondary_controller->raw.rep;
    if (*(unsigned char *)&g_gtmain_us_active_event_kind != 2) {
        secondaryMask = 0;
    }
    x = primaryMask | secondaryMask;
    v9 = x & 0x50;
#ifdef VERSION_EU
    v7 = g_gtmain_eu_pause_selected_idx;
    v8 = g_gtmain_eu_pause_item_count;
#else
    v7 = g_gtmain_pause_selected_idx;
    v8 = g_gtmain_pause_item_count;
#endif
    v3 = -1;
    switch (v9) {
    case 0x10:
        v7 -= 0x1;
        v3 = 0;
        if (v7 == -1) {
            v7 = v8 - 0x1;
        }
        break;
    case 0x40:
        ++v7;
        v3 = 0;
        if ((unsigned char)(v7 < v8) == 0) {
            v7 = 0;
        }
        break;
    }
#ifdef VERSION_EU
    g_gtmain_eu_pause_selected_idx = v7;
#else
    g_gtmain_pause_selected_idx = v7;
#endif
    v10 = g_gtmain_pause_active_list_ptr[v7];
    if (v3 >= 0) {
        play_race_sfx(v3);
        return;
    }
    if ((v1 & 0x6000) != 0) {
        v3 = 4;
        switch (v10) {
        case 1:
            g_gtmain_pause_active = 0;
            v3 = 2;
            break;
        case 3:
            *(char *)&g_gtmain_session_exit_code = 4;
            break;
        case 4:
        case 5:
            *(char *)&g_gtmain_session_exit_code = 1;
            break;
        case 2:
            *(char *)&g_gtmain_session_exit_code = 5;
            break;
        case 6:
            *(char *)&g_gtmain_session_exit_code = 7;
            break;
        case PAUSE_ITEM_GHOST:
            g_gtmain_ghost_visibility_flag = g_gtmain_ghost_visibility_flag == 0;
            v3 = 4;
            break;
        }
    }
    if (v3 < 0) {
        return;
    }
    play_race_sfx(v3);
#else
    unsigned int v1;
    int v3;
    int v4;
    unsigned short v5;
    unsigned short v6;
    int v7;
    int v8;
    int v9;
    int v10;

    PlayerPad *pad = &g_gtmain_p1_pad_state;

    v1 = g_gtmain_p1_pad_state.raw.trig;
    if ((v1 & 8) != 0) {
        if (replay_mode == 1) {
            *(char *)&g_gtmain_session_exit_code = 4;
        }
        g_gtmain_pause_active = g_gtmain_pause_active == 0;
        play_race_sfx(2);
        return;
    }
    v4 = g_gtmain_pause_active;
    if (v4 == 0) {
        return;
    }
    v5 = pad->raw.trig;
    v6 = pad->raw.rep;
    v7 = g_gtmain_pause_selected_idx;
    v8 = g_gtmain_pause_item_count;
    v9 = (v5 | v6) & 0x50;
    v3 = -1;
    switch (v9) {
    case 0x10:
        v7 -= 0x1;
        v3 = 0;
        if (v7 == -1) {
            v7 = v8 - 0x1;
        }
        break;
    case 0x40:
        ++v7;
        v3 = 0;
        if ((unsigned char)(v7 < v8) == 0) {
            v7 = 0;
        }
        break;
    }
    g_gtmain_pause_selected_idx = v7;
    if (v3 >= 0) {
        play_race_sfx(v3);
        return;
    }
    if ((v1 & 0x6000) != 0) {
        v10 = *g_gtmain_pause_active_list_ptr[v7];
        v3 = 4;
        switch (v10) {
        case 0x3c:
            *(char *)&g_gtmain_session_exit_code = 4;
            break;
        case 0x3e:
            *(char *)&g_gtmain_session_exit_code = 1;
            break;
        case 0x50:
            *(char *)&g_gtmain_session_exit_code = 5;
            break;
        case 0x53:
            *(char *)&g_gtmain_session_exit_code = 7;
            break;
        default:
            g_gtmain_pause_active = 0;
            v3 = 2;
            break;
        }
    }
    if (v3 < 0) {
        return;
    }
    play_race_sfx(v3);
#endif
}
