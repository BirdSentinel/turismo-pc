#ifndef GTMENU_ITEM_LIST_H
#define GTMENU_ITEM_LIST_H

/* A shop page's list of heap nodes; every node begins with its prev/next links
 * (a car's node is a CarListItem). */
typedef struct ItemNode {
    struct ItemNode *prev;
    struct ItemNode *next;
} ItemNode;

typedef struct ItemList {
    ItemNode *head;
    ItemNode *tail;
    int count;
    int cleared_tail_reserved; /* 4 bytes item_list_init clears; nothing reads them */
} ItemList;

void item_list_init(ItemList *list);
void item_list_clear(ItemList *list);

#endif
