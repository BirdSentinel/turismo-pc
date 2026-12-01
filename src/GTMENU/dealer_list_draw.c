/* Draws a list widget of a menu page through its scroll list. */
#include "page_widget.h"

int scroll_list_render_gtmenu();

void dealer_list_draw(int ot, int widget)
{
    ScrollList *list;

    list = ((PageWidget *)widget)->list;
    if (list != 0 && list->type == 3) {
        scroll_list_render_gtmenu(ot, list);
    }
}
