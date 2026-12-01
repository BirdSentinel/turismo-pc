/* Menu runner: drops the top screen; -1 when only the bottom one is left. */
#include "menu_context.h"

extern int g_gtmain_menu_runner_ptr;

int menu_stack_pop(void)
{
    struct MenuContext *menu;
    int result;

    menu = (struct MenuContext *)g_gtmain_menu_runner_ptr;
    if (menu->depth > 0) {
        menu->depth--;
        result = 0;
    } else {
        result = -1;
    }
    return result;
}
