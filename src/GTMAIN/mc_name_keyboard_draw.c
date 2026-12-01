void keyboard_draw();
#if defined(VERSION_US) || defined(VERSION_EU)
char g_gtmain_replay_title_kb_state[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 31, 0, 0, 0, 0, 0 };
void mc_name_keyboard_draw(int ot, int x, int y, int state, int shade)
{
    int v1;

    v1 = x + 0x20;
    keyboard_draw(ot, (int)g_gtmain_replay_title_kb_state, v1, y + 0x30, shade);
}
#else
char g_gtmain_setting_name_kb_state[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 17, 0, 0, 0, 0, 0 };
#include "scroll_menu.h"
struct ScrollMenu replay_list_menu = { 0, 0, 0, 4, 0, 0, 36, 4, 1, 0, 0, 0 };
asm("\t.globl g_gtmain_mc_replay_list_menu\ng_gtmain_mc_replay_list_menu = replay_list_menu\n"
    "\t.globl g_gtmain_mc_replay_list_cursor\ng_gtmain_mc_replay_list_cursor = replay_list_menu + 1\n"
    "\t.globl g_gtmain_mc_replay_list_visible\ng_gtmain_mc_replay_list_visible = replay_list_menu + 2\n"
    "\t.globl g_gtmain_mc_replay_list_items_ptr\ng_gtmain_mc_replay_list_items_ptr = replay_list_menu + 4\n");
void mc_name_keyboard_draw(int ot, int x, int y, int state, int shade)
{
    int v1;

    v1 = x + 0x20;
    keyboard_draw(ot, (int)g_gtmain_setting_name_kb_state, v1, y + 0x30, shade);
}
#endif
asm("\t.globl\tmc_edit_field_draw\nmc_edit_field_draw = mc_name_keyboard_draw\n");
