/* License records screen: tab and list input. */
#include "menu_scroll.h"
#include "menu_input.h"

extern char *g_gtmain_menu_runner_ptr;
extern char g_gtmain_records_course_grid_state[];
extern char g_gtos_frontend_scroll_state[];
void menu_bgm_poll(void);
void kanji_enable(void);
int tab_bar_input(char *, unsigned short *);
void scroll_menu_clamp_window(struct ScrollMenu *);
void menu_play_sfx_gtmain(int);

int license_records_update(void)
{
    struct InputState *input = (struct InputState *)g_gtmain_menu_runner_ptr;
    int ret = 0;
    menu_bgm_poll();
    if (input->active != 0) {
        int choice;
        kanji_enable();
        tab_bar_input(g_gtmain_records_course_grid_state, &input->edge_mask);
        choice = scroll_menu_input((struct ScrollMenu *)g_gtos_frontend_scroll_state, &input->edge_mask);
        scroll_menu_clamp_window((struct ScrollMenu *)g_gtos_frontend_scroll_state);
        if (choice == SCROLL_MENU_CANCEL) {
            menu_play_sfx_gtmain(2);
            ret = 1;
        } else if (choice != SCROLL_MENU_NONE) {
            menu_play_sfx_gtmain(4);
            ret = 1;
        }
    }
    return ret;
}
