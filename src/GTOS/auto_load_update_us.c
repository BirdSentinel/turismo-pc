#ifdef VERSION_US
#include "menu_input.h"

extern struct InputState *g_gtos_us_active_input_state_ptr;
extern char g_gtos_lang_select_screen_us[];
extern char g_gtos_title_tile_map_eu_or_exit_us[];
extern signed char g_gtos_autoload_display_state_us;
extern unsigned char g_gtos_us_selected_language;

int auto_load_step(void);
int menu_push_screen(int);

signed char g_gtos_lang_select_state_us[4] = { 1, 0, 0, 0 };
unsigned short g_gtos_lang_cursor_offsets_us[12] = {
    0, 0, 0x00b8, 0x0029, 0x00b8, 0x004b, 0x00b8, 0x006d, 0x00b8, 0x008e, 0x00b8, 0x00b0
};
asm(
    "\t.globl\tg_gtos_lang_select_state_eu\ng_gtos_lang_select_state_eu = g_gtos_lang_select_state_us\n"
    "\t.globl\tg_gtos_lang_select_skip_flag\ng_gtos_lang_select_skip_flag = g_gtos_lang_select_state_us + 1\n"
);

int auto_load_update(void)
{
    int ret = 0;

    if (g_gtos_us_active_input_state_ptr->active != 0) {
        int res = auto_load_step();
        g_gtos_autoload_display_state_us = res;
        if (res == 4) {
            if (g_gtos_lang_select_state_us[1] != 0) {
                ret = 3;
                menu_push_screen((int)g_gtos_title_tile_map_eu_or_exit_us);
            } else {
                ret = 3;
                menu_push_screen((int)g_gtos_lang_select_screen_us);
                if ((g_gtos_lang_select_state_us[0] = g_gtos_us_selected_language) == 0) {
                    g_gtos_lang_select_state_us[0] = 1;
                }
            }
        }
    }
    return ret;
}
#endif
