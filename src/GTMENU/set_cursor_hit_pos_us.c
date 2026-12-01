/* Move the menu pointer and hit-test it against the page's navigation boxes. */
#ifdef VERSION_US
extern short g_gtmenu_pointer_x;
extern short g_gtmenu_pointer_y;
int cursor_hit_test_rects(int x, int y);

int move_cursor_pos_us(short x, short y)
{
    g_gtmenu_pointer_x = x;
    g_gtmenu_pointer_y = y;
    return cursor_hit_test_rects(x, y);
}
#endif
