/* Menu runner: stores a mode (its callers pass 0, 1, 2 or 4) in the running menu. */
#include "menu_context.h"

extern int g_gtmain_menu_runner_ptr;

void menu_set_fade_speed(int value)
{
    ((struct MenuContext *)g_gtmain_menu_runner_ptr)->footer_mode = value;
}
asm("\t.globl\tmenu_set_footer_mode\nmenu_set_footer_mode = menu_set_fade_speed\n");
