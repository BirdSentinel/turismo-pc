/* Shop lists: offer a maker's used cars, from this cycle's used-car table, as a car list. */
#include "car_list.h"

/* One used car: its price in thousands, and its colour << 9 | car database index. */
typedef struct {
    unsigned short price;
    unsigned short car;
} UsedCar;

typedef struct {
    int count;
    UsedCar cars[1];
} UsedCarList;

extern char g_gtmenu_car_list_primary[];
int used_car_cycle_index(void);
void used_car_table_bind(void);
int used_car_get_cycle(int);
int *used_car_find_maker(char, int *);
int find_carcode_index(int);
struct CarListItem *item_list_alloc_node(void);
void item_list_append(void *, struct CarListItem *);

void car_list_add_used(char maker, int list_type)
{
    struct CarDbEntry *entries = car_db_get_table(13)->entries;
    int cycle = used_car_cycle_index();
    UsedCarList *list;
    int i;

    used_car_table_bind();
    list = (UsedCarList *)used_car_find_maker(maker, (int *)used_car_get_cycle(cycle));
    for (i = 0; i < list->count; i++) {
        unsigned short index = list->cars[i].car & 0x1ff;
        struct CarDbEntry *entry = &entries[index];
        if (find_carcode_index((int)entry) >= 0 && entry->flag == 0) {
            struct CarListItem *item = item_list_alloc_node();
            item->kind = 0;
            item->list_type = list_type;
            item->entry.car = entry;
            item->index = index;
            item->price = list->cars[i].price * 1000;
            if (item->price == 0) {
                item->not_for_sale = 1;
            } else {
                item->not_for_sale = 0;
            }
            item->color = list->cars[i].car >> 9;
            item_list_append(g_gtmenu_car_list_primary, item);
        }
    }
}
