/* Menu list without input: runs the slide timer and reports no choice. */
#include "menu_list.h"

int menu_list_idle(struct MenuList *list)
{
    if (list->direction) {
        if (++list->timer >= 12) {
            list->direction = MENU_SLIDE_NONE;
            list->timer = 0;
        }
    }
    return -1;
}
