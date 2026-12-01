/* Setting-name keyboard and scroll menu for saved replays. */
#ifdef VERSION_EU
char g_gtmain_btn_label_r[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 17, 0, 0, 0, 0, 0 };
asm("\t.globl g_gtmain_setting_name_kb_state\ng_gtmain_setting_name_kb_state = g_gtmain_btn_label_r\n");
#include "scroll_menu.h"
struct ScrollMenu replay_list_menu = { 0, 0, 0, 4, 0, 0, 36, 4, 1, 0, 0, 0 };
asm("\t.globl g_gtmain_mc_replay_list_menu\ng_gtmain_mc_replay_list_menu = replay_list_menu\n"
    "\t.globl g_gtmain_mc_replay_list_cursor\ng_gtmain_mc_replay_list_cursor = replay_list_menu + 1\n"
    "\t.globl g_gtmain_mc_replay_list_visible\ng_gtmain_mc_replay_list_visible = replay_list_menu + 2\n"
    "\t.globl g_gtmain_mc_replay_list_items_ptr\ng_gtmain_mc_replay_list_items_ptr = replay_list_menu + 4\n");
void keyboard_draw();
void mc_setting_name_draw_eu(int ot, int x, int y, int draw_state, int shade)
{
    keyboard_draw(ot, (int)g_gtmain_btn_label_r, x + 0x20, y + 0x30, shade);
}
asm("\t.globl\tsetting_name_draw_eu\nsetting_name_draw_eu = mc_setting_name_draw_eu\n");
#endif
