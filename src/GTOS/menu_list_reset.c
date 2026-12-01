/* Menu list reset: the first item selected, no slide running. */
#include "menu_list.h"

void menu_list_reset(struct MenuList *list)
{
    list->selected = 0;
    list->previous = 0;
    list->direction = MENU_SLIDE_NONE;
}
