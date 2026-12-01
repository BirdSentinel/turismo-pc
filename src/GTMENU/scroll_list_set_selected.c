/* Set the selected row of the page's first or second scroll list. */
#include "scroll_list.h"

extern int g_gtmenu_scroll_list_primary;
extern int g_gtmenu_scroll_list_secondary;

void scroll_list_set_selected(int secondary, int sel)
{
    ScrollList *list;

    if (secondary == 0) {
        list = (ScrollList *)g_gtmenu_scroll_list_primary;
    } else {
        list = (ScrollList *)g_gtmenu_scroll_list_secondary;
    }
    list->sel = sel;
}
