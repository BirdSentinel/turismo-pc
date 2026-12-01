/* Race grid screen: menu input while the car on show spins. */
#include "menu_scroll.h"
#include "menu_input.h"
#include "menu.h"

extern signed char *g_gtmain_menu_runner_ptr;
extern signed char g_gtmain_quick_menu_show_car_flag;
void menu_bgm_poll(void);
void spin_quick_menu_car(void);
void menu_play_sfx_gtmain(int);

int race_grid_update(void)
{
    struct InputState *input = (struct InputState *)g_gtmain_menu_runner_ptr;
    int ret = 0;
    menu_bgm_poll();
    spin_quick_menu_car();
    g_gtmain_quick_menu_show_car_flag = 0;
    if (input->active != 0) {
        g_gtmain_quick_menu_show_car_flag = 1;
        switch (scroll_menu_input(&g_gtmain_race_grid_menu_screen.menu, &input->edge_mask)) {
        case SCROLL_MENU_NONE:
            break;
        case SCROLL_MENU_CANCEL:
            g_gtmain_quick_menu_show_car_flag = 0;
            menu_play_sfx_gtmain(2);
            ret = 1;
            break;
        default:
            g_gtmain_quick_menu_show_car_flag = 0;
            menu_play_sfx_gtmain(4);
            ret = 1;
            break;
        }
    }
    return ret;
}
