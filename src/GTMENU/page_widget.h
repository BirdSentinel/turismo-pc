#ifndef GTMENU_PAGE_WIDGET_H
#define GTMENU_PAGE_WIDGET_H

#include "scroll_list.h"

/* A widget on a menu page, linked in g_gtmenu_widget_list: its box, its
   scroll list and its type. */
typedef struct PageWidget {
    short x;
    short y;
    short w;
    short h;
    ScrollList *list;
    int type;
    struct PageWidget *next;
} PageWidget;

/* g_gtmenu_widget_list: the current page's widgets, appended at tail. */
typedef struct PageWidgetList {
    PageWidget *head;
    PageWidget *tail;
    int tail_reserved; /* cleared by page_widgets_reset */
} PageWidgetList;

#endif
