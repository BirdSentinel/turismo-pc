/* Height in pixels of a scroll menu's visible rows and the gaps between them. */
#include "scroll_menu.h"

int scroll_menu_total_height(const struct ScrollMenu *menu)
{
    int rows;
    int height;
    int gap;

    rows = menu->rows;
    height = menu->item_height;
    gap = menu->item_gap;
    return rows * height + (rows - 1) * gap;
}
