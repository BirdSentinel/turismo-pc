#ifndef GTMENU_SCROLL_LIST_H
#define GTMENU_SCROLL_LIST_H

/* A doubly linked list of menu items (item_list_*); each 0x18-byte node starts with its
 * prev and next links. */
typedef struct ItemList {
    void *head;
    void *tail;
    int count;
    int tail_unused_reserved;
} ItemList;

/* A scrolling list box on a menu page (type 3): its box, its items and the selected row.
 * draw, when set, replaces the default list drawing. */
typedef struct ScrollList {
    int type;
    short x;
    short y;
    short w;
    short h;
    int (*draw)();
    ItemList *items;
    short sel;
    short scroll_y;
} ScrollList;

#endif
