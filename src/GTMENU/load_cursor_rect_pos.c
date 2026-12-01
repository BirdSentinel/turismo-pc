/* Cursor navigation: read the current rect list's saved cursor position. */

typedef struct {
    int count;
    char data[400];
    short x;
    short y;
} NavRectList;

extern int g_gtmenu_nav_rect_state; /* first word: the current NavRectList */

static void load_cursor_rect_pos(int *x, int *y)
{
    *x = ((NavRectList *)g_gtmenu_nav_rect_state)->x;
    *y = ((NavRectList *)g_gtmenu_nav_rect_state)->y;
}
