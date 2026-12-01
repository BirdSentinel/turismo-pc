/* Menu runner: the frame loop's done test; 2 once the running menu is exiting, else 0. */
#include "menu_context.h"

extern int g_gtmain_menu_runner_ptr;

int menu_system_done(void)
{
    struct MenuContext *menu;
    int exiting;

    menu = (struct MenuContext *)g_gtmain_menu_runner_ptr;
    if (menu->pad == 0) {
        exiting = 0;
    } else {
        exiting = (menu->exiting != 0) << 1;
    }
    return exiting;
}
