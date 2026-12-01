/* The garage's car list: every car the player owns, appended to the primary car list. */
#include "car_list.h"

extern char g_gtmenu_car_list_primary[];
int garage_car_count(void);
unsigned short *garage_get_car(int);
struct CarListItem *item_list_alloc_node(void);
void item_list_append(void *, struct CarListItem *);

void car_list_add_garage(unsigned char list_type)
{
    struct CarDbEntry *entries = car_db_get_table(13)->entries;
    int count = garage_car_count();
    int i;

    for (i = 0; i < count; i++) {
        unsigned short *car = garage_get_car(i);
        struct CarListItem *item = item_list_alloc_node();
        item->kind = 0;
        item->list_type = list_type;
        item->entry.car = &entries[*car & 0x0fff];
        item->index = i;
        item->price = 0;
        item->not_for_sale = 0;
        item_list_append(g_gtmenu_car_list_primary, item);
    }
}
