/* Scroll menu: selects an item, clamped to the menu, remembering the previous selection. */
#include "scroll_menu.h"

void scroll_menu_set_selected_gtmain(struct ScrollMenu *menu, int selected)
{
    menu->previous = menu->selected;
    if (selected < 0) {
        selected = 0;
    }
    if (selected >= menu->count) {
        selected = menu->count - 1;
    }
    menu->selected = selected;
}
asm("\t.globl\tscroll_menu_set_selected\nscroll_menu_set_selected = scroll_menu_set_selected_gtmain\n");
