/* Draws a list widget of a menu page through its scroll list. */
#ifdef VERSION_EU
#include "page_widget.h"

int scroll_list_render_gtmenu();

void list_garage_draw_eu(int ot, int widget)
{
    ScrollList *list;

    list = ((PageWidget *)widget)->list;
    if (list != 0 && list->type == 3) {
        scroll_list_render_gtmenu(ot, list);
    }
}
#endif
