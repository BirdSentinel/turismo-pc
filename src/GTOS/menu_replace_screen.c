/* Menu screen stack: puts a screen in place of the top one. */
#include "menu_context.h"

extern struct MenuContext *g_gtos_active_menu_ctx;

static void menu_replace_screen(struct GTScreenDescriptor *screen)
{
    struct MenuContext *menu = g_gtos_active_menu_ctx;

    menu->screens[menu->depth] = screen;
}
