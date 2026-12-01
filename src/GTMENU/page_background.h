#ifndef GTMENU_PAGE_BACKGROUND_H
#define GTMENU_PAGE_BACKGROUND_H

#include "page_node.h"

extern PageNode *g_gtmenu_page_pending_bg_node;

void set_page_background_image(int list, char *name);
void set_page_background_color(int color);

#endif
