/* Scroll menu: takes the selected row as the previous one. */
#include "scroll_menu.h"

int scroll_menu_sync_previous_gtos(struct ScrollMenu *menu)
{
    unsigned char selected;

    selected = menu->selected;
    menu->previous = selected;
    return selected;
}
