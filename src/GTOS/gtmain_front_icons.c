/* GTMAIN frontend menu state and its 38 shared icons. */
#include "scroll_menu.h"

static struct ScrollMenu frontend_scroll_state = { 1, 0, 4, 16, 0, 1, 16, 18, 1, 0, 0, 0 };
static struct FrontendGridState {
    unsigned char count;
    unsigned char selected;
    short height;
    short step;
    short flags;
    void *items;
    unsigned char state;
    unsigned char initial_selection;
} frontend_grid_state = { 8, 0, 210, 16, 0, 0, 0, 0 };

#define GTMAIN_FRONT_ICONS
#include "gtos_icon_table.c"

asm("\t.globl g_gtos_frontend_scroll_state\ng_gtos_frontend_scroll_state = frontend_scroll_state\n"
    "\t.globl g_gtmain_records_course_grid_state\ng_gtmain_records_course_grid_state = frontend_grid_state\n"
    "\t.globl g_gtmain_frontend_icon_sprites\ng_gtmain_frontend_icon_sprites = k_gtos_frontend_icon_table\n"
    "\t.globl k_gtos_front_icon7_tpage\nk_gtos_front_icon7_tpage = k_gtos_frontend_icon_table + 0x71\n"
    "\t.globl k_gtos_front_icon7_wh\nk_gtos_front_icon7_wh = k_gtos_frontend_icon_table + 0x78\n"
    "\t.globl k_gtos_front_icon7_uv\nk_gtos_front_icon7_uv = k_gtos_frontend_icon_table + 0x7c\n"
    "\t.globl g_gtmain_tuning_digit_and_cursor_sprites\ng_gtmain_tuning_digit_and_cursor_sprites = k_gtos_frontend_icon_table + 0x110\n");

#if !defined(VERSION_US) && !defined(VERSION_EU)
asm("\t.globl k_gtos_front_icon0_tpage\nk_gtos_front_icon0_tpage = k_gtos_frontend_icon_table + 1\n"
    "\t.globl k_gtos_front_icon8_uv\nk_gtos_front_icon8_uv = k_gtos_frontend_icon_table + 0x8c\n"
    "\t.globl k_gtos_front_icon9_wh\nk_gtos_front_icon9_wh = k_gtos_frontend_icon_table + 0x98\n"
    "\t.globl g_gtos_tune_tab_icon_sprs\ng_gtos_tune_tab_icon_sprs = k_gtos_frontend_icon_table + 0x1c0\n");
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
asm("\t.globl g_gtos_tune_tab_icon_sprs\ng_gtos_tune_tab_icon_sprs = k_gtos_frontend_icon_table + 0x1c0\n");
#endif
