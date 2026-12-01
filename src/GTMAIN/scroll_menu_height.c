/* Height of the visible rows in a scroll menu. */
#include "menu_scroll.h"

int scroll_menu_height(const struct ScrollMenu *menu)
{
    int rows;
    int height;
    int gap;

    rows = menu->rows;
    height = menu->item_height;
    gap = menu->item_gap;
    return rows * height + (rows - 1) * gap;
}
