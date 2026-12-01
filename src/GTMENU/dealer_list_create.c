/* A dealer page's scroll list widget: the list of the primary items, its first slot selected,
   and the last selection restored when returning from page 661. */
#include "page_widget.h"

extern unsigned short g_gtmenu_prev_page_id;
int item_list_primary(void);
void *scroll_list_create_gtmenu(void *, int, int);
void scroll_list_set_slot_gtmenu(void *, int);
void scroll_list_activate_gtmenu(int);
void scroll_list_restore_selected(void);

typedef struct {
    ScrollList *list;
} CreatedList;

CreatedList dealer_list_create(PageWidget *widget)
{
    /* kept: the plain form compiles differently; cause not established */
    struct { int a, b; } zeroed;
    CreatedList result;
    ScrollList *list;

    zeroed.b = 0;
    zeroed.a = 0;
    list = scroll_list_create_gtmenu(widget, item_list_primary(), 1);
    if (list == 0) {
        result.list = 0;
        return result;
    }
    scroll_list_set_slot_gtmenu(list, 0);
    if (list->items->head != 0) {
        scroll_list_activate_gtmenu(2);
        if (g_gtmenu_prev_page_id == 661) {
            scroll_list_restore_selected();
        }
    }
    result.list = list;
    return result;
}
