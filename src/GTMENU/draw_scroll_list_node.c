/* Draws a scroll-list widget of a menu page. */
#include "page_widget.h"

int scroll_list_render_gtmenu();

void draw_scroll_list_node(int ot, int widget)
{
    ScrollList *list;

    list = ((PageWidget *)widget)->list;
    if (list != 0 && list->type == 3) {
        scroll_list_render_gtmenu(ot, list);
    }
}
