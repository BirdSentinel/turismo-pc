#ifdef VERSION_US
char setting_name_keyboard[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 17, 0, 0, 0, 0, 0 };
asm("\t.globl g_gtmain_setting_name_kb_state\ng_gtmain_setting_name_kb_state = setting_name_keyboard\n");
#include "scroll_menu.h"
struct ScrollMenu replay_list_menu = { 0, 0, 0, 4, 0, 0, 36, 4, 1, 0, 0, 0 };
asm("\t.globl g_gtmain_mc_replay_list_menu\ng_gtmain_mc_replay_list_menu = replay_list_menu\n"
    "\t.globl g_gtmain_mc_replay_list_cursor\ng_gtmain_mc_replay_list_cursor = replay_list_menu + 1\n"
    "\t.globl g_gtmain_mc_replay_list_visible\ng_gtmain_mc_replay_list_visible = replay_list_menu + 2\n"
    "\t.globl g_gtmain_mc_replay_list_items_ptr\ng_gtmain_mc_replay_list_items_ptr = replay_list_menu + 4\n");
void keyboard_draw();
void mc_setting_name_draw_us(int ot, int x, int y, int state, int shade)
{
    int v1;

    v1 = x + 0x20;
    keyboard_draw(ot, (int)setting_name_keyboard, v1, y + 0x30, shade);
}
#ifdef VERSION_US
asm("\t.globl\tsetting_name_draw_us\nsetting_name_draw_us = mc_setting_name_draw_us\n");
#endif
#endif
