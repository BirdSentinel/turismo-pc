/* Scroll menu: selects an item, clamped to the menu, remembering the previous selection. */
#include "scroll_menu.h"

void scroll_menu_set_selected(int menu_addr, int selected)
{
    struct ScrollMenu *menu = (struct ScrollMenu *)menu_addr;

    menu->previous = menu->selected;
    if (selected < 0) {
        selected = 0;
    }
    if (selected >= menu->count) {
        selected = menu->count - 1;
    }
    menu->selected = selected;
}
