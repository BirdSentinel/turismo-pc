/* The trade garage's car list: every car in the trade garage, appended to the primary car
   list. */
#include "car_list.h"

extern char g_gtmenu_car_list_primary[];
void item_list_append(void *, struct CarListItem *);
struct CarListItem *item_list_alloc_node(void);
int trade_garage_count(void);
unsigned short *trade_garage_get_car(int);

void car_list_add_trade_garage(void)
{
    struct CarDbEntry *entries;
    int count;
    int i;
    unsigned short *car;
    struct CarListItem *item;
    int list_type;

    entries = car_db_get_table(13)->entries;
    count = trade_garage_count();
    i = 0;
    if (i < count) {
        list_type = 2;
        do {
            car = trade_garage_get_car(i);
            item = item_list_alloc_node();
            item->kind = 0;
            item->list_type = list_type;
            item->entry.car = &entries[*car & 0xfff];
            item->index = i;
            item->price = 0;
            item->not_for_sale = 0;
            item_list_append(g_gtmenu_car_list_primary, item);
            i++;
        } while (i < count);
    }
}
