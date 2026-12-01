/* Shop lists: empty a list. */
#include "item_list.h"

void item_list_init(ItemList *list)
{
    list->head = 0;
    list->tail = 0;
    list->cleared_tail_reserved = 0;
    list->count = 0;
}
