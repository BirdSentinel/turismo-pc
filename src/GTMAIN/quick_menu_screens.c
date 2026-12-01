/* The race quick menus' screen inits, and the menus and screens they run. */
#include "menu.h"
#include "menu_scroll.h"
#include "gt_screen_descriptor.h"
#include "quick_menu.h"

#if defined(VERSION_US) || defined(VERSION_EU)
#include "gtmain_race_menu_data_west.inc"
#else
#include "gtmain_race_menu_data_jp.inc"
#endif

void menu_bgm_play(int);

static int quick_menu_hifi_init(void)
{
    menu_bgm_play(22);
    g_gtmain_qm_hifi_items[0].flags &= 0x3f;
    g_gtmain_qm_hifi_items[3].flags &= 0x3f;
    if (g_gtmain_quick_menu_state.can_replay == 0) {
        g_gtmain_qm_hifi_items[0].flags |= 0x40;
        g_gtmain_qm_hifi_items[3].flags |= 0x40;
    }
    scroll_menu_reset_gtmain(&g_gtmain_qm_hifi_menu);
    return 0;
}

static int quick_menu_single_race_init(void)
{
    menu_bgm_play(22);
    g_gtmain_qm_single_race_items[0].flags &= 0x3f;
    g_gtmain_qm_single_race_items[3].flags &= 0x3f;
    if (g_gtmain_quick_menu_state.can_replay == 0) {
        g_gtmain_qm_single_race_items[0].flags |= 0x40;
        g_gtmain_qm_single_race_items[3].flags |= 0x40;
    }
    scroll_menu_reset_gtmain(&g_gtmain_qm_single_race_menu);
    return 0;
}

static int quick_menu_start_init(void)
{
    menu_bgm_play(22);
    scroll_menu_reset_gtmain(&g_gtmain_qm_start_menu);
    return 0;
}

#if defined(VERSION_US) || defined(VERSION_EU)
int quick_menu_time_attack_init(void)
{
    menu_bgm_play(22);
    g_gtmain_qm_time_attack_items[0].flags &= 0x3f;
    g_gtmain_qm_time_attack_items[4].flags &= 0x3f;
    if (g_gtmain_quick_menu_state.can_replay == 0) {
        g_gtmain_qm_time_attack_items[0].flags |= 0x40;
        g_gtmain_qm_time_attack_items[4].flags |= 0x40;
    }
    scroll_menu_reset_gtmain(&g_gtmain_qm_time_attack_menu);
    return 0;
}
#else
int quick_menu_time_attack_init(void)
{
    menu_bgm_play(22);
    g_gtmain_qm_time_attack_items[0].flags &= 0x3f;
    g_gtmain_qm_time_attack_items[3].flags &= 0x3f;
    if (g_gtmain_quick_menu_state.can_replay == 0) {
        g_gtmain_qm_time_attack_items[0].flags |= 0x40;
        g_gtmain_qm_time_attack_items[3].flags |= 0x40;
    }
    scroll_menu_reset_gtmain(&g_gtmain_qm_time_attack_menu);
    return 0;
}
#endif

static int quick_menu_2p_battle_init(void)
{
    menu_bgm_play(22);
    g_gtmain_qm_2p_vs_items[0].flags &= 0x3f;
    g_gtmain_qm_2p_vs_items[2].flags &= 0x3f;
    if (g_gtmain_quick_menu_state.can_replay == 0) {
        g_gtmain_qm_2p_vs_items[0].flags |= 0x40;
        g_gtmain_qm_2p_vs_items[2].flags |= 0x40;
    }
    scroll_menu_reset_gtmain(&g_gtmain_qm_2p_vs_menu);
    return 0;
}

static int quick_menu_challenge_init(void)
{
    menu_bgm_play(22);
    g_gtmain_qm_challenge_items[0].flags &= 0x3f;
    g_gtmain_qm_challenge_items[3].flags &= 0x3f;
    if (g_gtmain_quick_menu_state.can_replay == 0) {
        g_gtmain_qm_challenge_items[0].flags |= 0x40;
        g_gtmain_qm_challenge_items[3].flags |= 0x40;
    }
    scroll_menu_reset_gtmain(&g_gtmain_qm_challenge_menu);
    return 0;
}

static int quick_menu_championship_init(void)
{
    struct ScrollMenu *menu;
    int rows;

    menu_bgm_play(22);
    g_gtmain_qm_championship_next_items[0].flags &= 0x3f;
    g_gtmain_qm_championship_next_items[2].flags &= 0x3f;
    g_gtmain_qm_championship_end_items[0].flags &= 0x3f;
    g_gtmain_qm_championship_end_items[1].flags &= 0x3f;
    if (g_gtmain_quick_menu_state.can_replay == 0) {
        g_gtmain_qm_championship_next_items[0].flags |= 0x40;
        g_gtmain_qm_championship_next_items[2].flags |= 0x40;
        g_gtmain_qm_championship_end_items[0].flags |= 0x40;
        g_gtmain_qm_championship_end_items[1].flags |= 0x40;
    }
    menu = &g_gtmain_qm_championship_menu;
    rows = 3;
    g_gtmain_quick_menu_state.actions = k_gtmain_qm_championship_end_actions;
    menu->items = g_gtmain_qm_championship_end_items;
    if (g_gtmain_quick_menu_state.has_next_session != 0) {
        menu->items = g_gtmain_qm_championship_next_items;
        g_gtmain_quick_menu_state.actions = k_gtmain_qm_championship_next_actions;
    }
    menu->rows = rows;
    menu->count = rows;
    scroll_menu_reset_gtmain(menu);
    return 0;
}
