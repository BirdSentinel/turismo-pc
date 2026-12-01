/*
 * Tune menu page lookups: Japan's setup page by kind here; the Western builds
 * keep the tune group menus and the part summary screen in this unit instead.
 */
#if defined(VERSION_US) || defined(VERSION_EU)
#include "gt_screen_descriptor.h"
extern char g_gtmain_str_tune_change_parts_title[];
int tune_part_summary_input(void);
int change_parts_init(void);
int menu_screen_noop(void);
int tune_part_summary_draw(int, int, int, int, int);
struct GTScreenDescriptor tune_part_summary_screen = {
    0, g_gtmain_str_tune_change_parts_title, tune_part_summary_input, tune_part_summary_draw, change_parts_init, menu_screen_noop, 10,
};
asm("\t.globl g_gtmain_change_parts_screen_desc\ng_gtmain_change_parts_screen_desc = tune_part_summary_screen\n"
#ifdef VERSION_US
    "\t.globl g_gtmain_btn_label_l1\ng_gtmain_btn_label_l1 = tune_part_summary_screen\n"
#endif
);
struct TuneGroupMenu;
extern struct TuneGroupMenu g_tune_group_0, g_tune_group_1, g_tune_group_2, g_tune_group_3;
void *tune_group_menus[4] = {
    &g_tune_group_0, &g_tune_group_1, &g_tune_group_2, &g_tune_group_3,
};

int tune_group_menu(int group)
{
    return ((int *)tune_group_menus)[group];
}
#else
extern void *tune_setup_pages[];

int tune_setup_page(int kind)
{
    return ((int *)tune_setup_pages)[kind];
}

extern char g_gtmain_setup_suspension_page[], g_gtmain_setup_engine_page[], g_gtmain_setup_aero_page[];
void *tune_setup_pages[3] = { g_gtmain_setup_suspension_page, g_gtmain_setup_engine_page, g_gtmain_setup_aero_page };
#endif
