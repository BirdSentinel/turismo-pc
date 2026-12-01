/* Trade screen: create the page's car list widget from the primary item list. */
#include "scroll_list.h"

typedef struct {
    ScrollList *list;
} WidgetResult;

extern int g_gtmenu_trade_list_rect_lo;
extern int g_gtmenu_trade_list_rect_hi;
ItemList *item_list_primary(void);
ScrollList *scroll_list_create_gtmenu(void *box, ItemList *items, int price_mode);
void scroll_list_set_slot_gtmenu(ScrollList *list, int secondary);

WidgetResult trade_list_create(int *box, int keep)
{
    WidgetResult res;
    ItemList *items;
    ScrollList *list;

    if (keep == 0) {
        g_gtmenu_trade_list_rect_lo = box[0];
        g_gtmenu_trade_list_rect_hi = box[1];
    }
    items = item_list_primary();
    list = scroll_list_create_gtmenu(box, items, 2);
    scroll_list_set_slot_gtmenu(list, 0);
    res.list = list;
    return res;
}
