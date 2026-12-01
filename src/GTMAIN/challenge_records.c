/* Update of the challenge Records screen: scrolls its list and leaves on cancel or a choice. */
#include "menu_scroll.h"
extern char *g_gtmain_menu_runner_ptr;
extern char g_gtos_frontend_scroll_state[];
void menu_bgm_poll(void);
void scroll_menu_clamp_window(char *);
void menu_play_sfx_gtmain(int);

int challenge_records_update(void)
{
    char *pad = g_gtmain_menu_runner_ptr;
    int ret = 0;
    menu_bgm_poll();
    if (pad[0] != 0) {
        int r = scroll_menu_input((struct ScrollMenu *)g_gtos_frontend_scroll_state, pad + 2);
        scroll_menu_clamp_window(g_gtos_frontend_scroll_state);
        if (r == -2) {
            menu_play_sfx_gtmain(2);
            ret = 1;
        } else if (r != -1) {
            menu_play_sfx_gtmain(4);
            ret = 1;
        }
    }
    return ret;
}
