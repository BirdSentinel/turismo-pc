/* Cursor navigation: save the cursor position in the current rect list. */
#include "nav_rect.h"

extern NavRectState g_gtmenu_nav_rect_state;

void save_cursor_rect_pos(short x, short y)
{
    g_gtmenu_nav_rect_state.cur->x = x;
    g_gtmenu_nav_rect_state.cur->y = y;
}
