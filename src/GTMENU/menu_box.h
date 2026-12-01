#ifndef GTMENU_MENU_BOX_H
#define GTMENU_MENU_BOX_H

/* A screen box by its corners. */
struct MenuBox {
    short left, top, right, bottom;
} __attribute__((aligned(4)));

#endif
