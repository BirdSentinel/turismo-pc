#ifndef SCROLL_MENU_H
#define SCROLL_MENU_H

/* Menu rows, selection and scroll animation shared by the shell and race menus. */
struct ScrollMenuItem {
    unsigned char flags;
    unsigned char param;
    void *data;
};

struct ScrollMenu {
    signed char count;
    signed char selected;
    signed char rows;
    signed char extra_y;
    struct ScrollMenuItem *items;
    unsigned char align_flags;
    signed char item_height;
    signed char item_gap;
    signed char wrap;
    signed char previous;
    signed char scroll_direction;
    signed char scroll_timer;
};

/* Scroll menu input results other than a chosen row. */
#define SCROLL_MENU_NONE (-1)
#define SCROLL_MENU_CANCEL (-2)

#endif
