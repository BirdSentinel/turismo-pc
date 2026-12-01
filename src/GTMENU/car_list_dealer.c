/* The dealer's car list: every car of one maker in the car database that matches the
   dealer's codes and has a car code, appended to the primary car list. */
#include "car_list.h"

extern char g_gtmenu_car_list_primary[];
int find_carcode_index(int);
struct CarListItem *item_list_alloc_node(void);
void item_list_append(void *, struct CarListItem *);

void car_list_add_dealer(char maker, int list_type, char code_letter, int flag)
{
    struct CarDb *db;
    struct CarDbEntry *entries;
    struct CarDbEntry *entry;
    struct CarListItem *item;
    char code_1bc;
    int i;

    db = car_db_get_table(13);
    entries = db->entries;
    code_1bc = '0';
    for (i = 0; i < db->count; i++) {
        entry = &entries[i];
        if (entry->code[0] == maker && entry->code[4] == code_letter && entry->dealer_code == code_1bc && entry->flag == flag
            && find_carcode_index((int)entry) >= 0) {
            item = item_list_alloc_node();
            item->entry.car = entry;
            item->kind = 0;
            item->list_type = list_type;
            item->index = i;
            item->price = 0;
            if (item->entry.car->price == 0) {
                item->not_for_sale = 1;
            } else {
                item->not_for_sale = 0;
            }
            item_list_append(g_gtmenu_car_list_primary, item);
        }
    }
}
