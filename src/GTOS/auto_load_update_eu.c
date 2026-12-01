#ifdef VERSION_EU
#include "menu_input.h"

extern struct InputState *g_gtos_eu_active_input_state_ptr;
char g_gtos_lang_select_state_eu[4] = { 1, 0, 0, 0 };
unsigned short g_gtos_lang_cursor_offsets_eu[12] = {
    0, 0, 0x00b8, 0x0029, 0x00b8, 0x004b, 0x00b8, 0x006d, 0x00b8, 0x008e, 0x00b8, 0x00b0
};
asm("\t.globl\tg_gtos_lang_select_skip_flag\ng_gtos_lang_select_skip_flag = g_gtos_lang_select_state_eu + 1\n");
extern char g_gtos_lang_select_screen_eu[];
extern char g_gtos_exit_screen_eu[];
extern char g_gtos_autoload_display_state_eu;
extern unsigned char g_gtos_eu_selected_language;


int auto_load_step(void);
int menu_push_screen(int);

int auto_load_update(void)
{
    int ret = 0;

    if (g_gtos_eu_active_input_state_ptr->active != 0) {
        int res = auto_load_step();
        g_gtos_autoload_display_state_eu = res;
        if (res == 4) {
            if (g_gtos_lang_select_state_eu[1] != 0) {
                ret = 3;
                menu_push_screen((int)g_gtos_exit_screen_eu);
            } else {
                ret = 3;
                menu_push_screen((int)g_gtos_lang_select_screen_eu);
                if ((g_gtos_lang_select_state_eu[0] = g_gtos_eu_selected_language) == 0) {
                    g_gtos_lang_select_state_eu[0] = 1;
                }
            }
        }
    }
    return ret;
}
#endif
