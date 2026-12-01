#ifndef VERSION_US
extern short g_gtmenu_pointer_x;
extern short g_gtmenu_pointer_y;
int cursor_hit_test_rects();

int move_cursor_pos(short x, short y)
{
    g_gtmenu_pointer_x = x;
    g_gtmenu_pointer_y = y;
    return cursor_hit_test_rects(x, y);
}
#endif
