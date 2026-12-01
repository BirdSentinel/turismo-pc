#ifdef VERSION_EU
extern char g_gtos_lang_select_state_eu[];
extern char g_gtos_exit_screen_eu[];

#include "menu_input.h"

extern struct InputState *g_gtos_eu_active_input_state_ptr;

int menu_push_screen(int);
void menu_play_sfx(int);
void shell_xa_poll(void);

int language_select_update(void)
{
    struct InputState *input = g_gtos_eu_active_input_state_ptr;
    int result;
    unsigned short buttons;

    shell_xa_poll();
    result = 0;
    if (input->active) {
        buttons = input->pressed | input->repeated;
        if (buttons & 0x6000) {
            menu_play_sfx(4);
            result = 3;
            menu_push_screen((int)g_gtos_exit_screen_eu);
        } else {
            if (buttons & 0x10) {
                menu_play_sfx(0);
                if (--g_gtos_lang_select_state_eu[0] <= 0) {
                    g_gtos_lang_select_state_eu[0] = 5;
                }
            }
            if (buttons & 0x40) {
                menu_play_sfx(0);
                if (++g_gtos_lang_select_state_eu[0] >= 6) {
                    g_gtos_lang_select_state_eu[0] = 1;
                }
            }
        }
    }
    return result;
}
#endif
