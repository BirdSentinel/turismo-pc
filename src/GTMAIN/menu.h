#ifndef GTMAIN_MENU_H
#define GTMAIN_MENU_H

#include "scroll_menu.h"
#include "gt_screen_descriptor.h"

/* A menu and the screen descriptor that presents it. */
struct ScrollMenuScreen {
    struct ScrollMenu menu;
    struct GTScreenDescriptor screen;
};

extern struct ScrollMenuScreen g_gtmain_race_grid_menu_screen;
extern struct ScrollMenu g_gtmain_qm_single_race_menu;
extern struct ScrollMenu g_gtmain_qm_start_menu;
extern struct ScrollMenu g_gtmain_qm_time_attack_menu;
extern struct ScrollMenu g_gtmain_qm_2p_vs_menu;
extern struct ScrollMenu g_gtmain_qm_challenge_menu;
extern struct ScrollMenu g_gtmain_qm_championship_menu;
extern struct ScrollMenu g_gtmain_qm_hifi_menu;

#endif
