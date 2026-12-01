#ifndef GTMAIN_MENU_SCROLL_H
#define GTMAIN_MENU_SCROLL_H

#include "scroll_menu.h"

int scroll_menu_height(const struct ScrollMenu *menu);
int scroll_menu_input(struct ScrollMenu *menu, unsigned short *pad);
void scroll_menu_reset_gtmain(struct ScrollMenu *menu);

#endif
