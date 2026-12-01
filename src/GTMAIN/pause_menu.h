#ifndef PAUSE_MENU_H
#define PAUSE_MENU_H

struct MenuBox {
    short x;
    short y;
    short w;
    short h;
};

enum { PAUSE_ITEM_GHOST = 7 };

void init_pause_menu(void);
void draw_pause_menu(void);

#endif
