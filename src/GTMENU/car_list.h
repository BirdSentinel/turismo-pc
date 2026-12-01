#ifndef GTMENU_CAR_LIST_H
#define GTMENU_CAR_LIST_H

#include "car_db.h"

/* A 0x18-byte node of the car list (item_list_*): a car (kind 0, drawn by
   scroll_list_draw_car_row) or a part (kind 1). A zero price shows the car database's price. */
typedef struct CarListItem {
    struct CarListItem *prev;
    struct CarListItem *next;
    unsigned char kind;
    unsigned char list_type; /* a car's list: 2 garage, 3 used cars, else dealer; a part's type */
    unsigned short index;    /* database index or garage slot; carinfo_open_car: index | colour << 12 */
    union {
        struct CarDbEntry *car;
        unsigned char *part; /* the part's row in its parts-database table */
    } entry;
    int price;
    unsigned char color;
    unsigned char not_for_sale;
    short tail_padding;
} CarListItem;

#endif
