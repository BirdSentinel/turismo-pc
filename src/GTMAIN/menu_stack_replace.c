/* Menu runner: puts a screen in place of the top one. */
#include "menu_context.h"

extern int g_gtmain_menu_runner_ptr;

void menu_stack_replace(int screen)
{
    struct MenuContext *menu;

    menu = (struct MenuContext *)g_gtmain_menu_runner_ptr;
    menu->screens[menu->depth] = (struct GTScreenDescriptor *)screen;
}
