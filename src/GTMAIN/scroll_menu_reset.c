/* Puts a scroll menu back on its first row with no scroll under way. */
#include "menu_scroll.h"

void scroll_menu_reset_gtmain(struct ScrollMenu *menu)
{
    menu->selected = 0;
    menu->previous = 0;
    menu->scroll_direction = 0;
}
