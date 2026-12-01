/* Shop lists: free every node of a list and empty it. */
#include "item_list.h"

void heap_free(void *);

void item_list_clear(ItemList *list)
{
    ItemNode *p = list->head;

    while (p != 0) {
        ItemNode *cur = p;
        p = p->next;
        heap_free(cur);
    }
    item_list_init(list);
}
