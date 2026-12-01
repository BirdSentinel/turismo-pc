/* Menu screen stack: returns to the previous screen; -1 when only the first is left. */
#include "menu_context.h"

extern struct MenuContext *g_gtos_active_menu_ctx;

int menu_pop_screen(void)
{
    struct MenuContext *menu = g_gtos_active_menu_ctx;
    int ret;

    if (menu->depth > 0) {
        menu->depth--;
        ret = 0;
    } else {
        ret = -1;
    }
    return ret;
}
