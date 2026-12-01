/* Menu screen stack: puts a screen on top; -1 when all sixteen are in use. */
#include "menu_context.h"

extern struct MenuContext *g_gtos_active_menu_ctx;

int menu_push_screen(int screen)
{
    struct MenuContext *menu = g_gtos_active_menu_ctx;

    if (menu->depth >= 15) {
        return -1;
    }
    menu->depth++;
    menu->screens[menu->depth] = (struct GTScreenDescriptor *)screen;
    return 0;
}
