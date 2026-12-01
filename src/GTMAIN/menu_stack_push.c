/* Menu runner: puts a screen on top of the stack; -1 when the stack is full. */
#include "menu_context.h"

extern int g_gtmain_menu_runner_ptr;

int menu_stack_push(int screen)
{
    struct MenuContext *menu;

    menu = (struct MenuContext *)g_gtmain_menu_runner_ptr;
    if (menu->depth >= 15) {
        return -1;
    }
    menu->depth++;
    menu->screens[menu->depth] = (struct GTScreenDescriptor *)screen;
    return 0;
}
asm("\t.globl\tmenu_push_screen\nmenu_push_screen = menu_stack_push\n");
