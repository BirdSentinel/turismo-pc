/* Move the pointer to the centre of a cursor rect and snap to the rect nearest it. */
extern int g_gtmenu_nav_rect_state; /* first word: the current rect list, 8-byte x, y, w, h rects from +4 */
extern short g_gtmenu_pointer_x;
extern short g_gtmenu_pointer_y;
int cursor_snap_nearest_rect(int x, int y);

static int snap_cursor_to_rect(int idx)
{
    int rect;
    int x;
    int y;

    rect = g_gtmenu_nav_rect_state + (idx << 3);
    x = *(unsigned short *)(rect + 4) + ((unsigned int)*(unsigned short *)(rect + 8) >> 1);
    g_gtmenu_pointer_x = x;
    y = *(unsigned short *)(rect + 6) + ((unsigned int)*(unsigned short *)(rect + 0xa) >> 1);
    g_gtmenu_pointer_y = y;
    return cursor_snap_nearest_rect(x << 0x10 >> 0x10, y << 0x10 >> 0x10);
}
