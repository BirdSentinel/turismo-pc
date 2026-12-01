extern int g_gtmenu_cursor_gliding;
extern int g_gtmenu_cursor_cur_x;
extern int g_gtmenu_cursor_target_x;
extern int g_gtmenu_cursor_cur_y;
extern int g_gtmenu_cursor_target_y;

void cursor_update_glide(void)
{
    int oldx;
    int oldy;
    int dstx;
    int dsty;
    int nx;
    int ny;

    if (g_gtmenu_cursor_gliding == 0) {
        return;
    }
    if (g_gtmenu_cursor_cur_x == g_gtmenu_cursor_target_x && g_gtmenu_cursor_cur_y == g_gtmenu_cursor_target_y) {
        g_gtmenu_cursor_gliding = 0;
    }
    oldx = g_gtmenu_cursor_cur_x;
    dstx = g_gtmenu_cursor_target_x;
    nx = (oldx * 2 + dstx) / 3;
    oldy = g_gtmenu_cursor_cur_y;
    dsty = g_gtmenu_cursor_target_y;
    ny = (oldy * 2 + dsty) / 3;
    g_gtmenu_cursor_cur_x = nx;
    g_gtmenu_cursor_cur_y = ny;
    if (oldx == nx) {
        g_gtmenu_cursor_cur_x = dstx;
    }
    if (oldy == g_gtmenu_cursor_cur_y) {
        g_gtmenu_cursor_cur_y = g_gtmenu_cursor_target_y;
    }
}
