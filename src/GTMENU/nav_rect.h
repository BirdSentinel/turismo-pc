#ifndef GTMENU_NAV_RECT_H
#define GTMENU_NAV_RECT_H

/* Cursor navigation: a list of rects the cursor moves between, and the cursor position saved with it. */
typedef struct {
    int count;
    char data[400];
    short x;
    short y;
} NavRectList;

/* g_gtmenu_nav_rect_state: the list in use, and the default list it starts as. */
typedef struct {
    NavRectList *cur;
    NavRectList def;
} NavRectState;

#endif
