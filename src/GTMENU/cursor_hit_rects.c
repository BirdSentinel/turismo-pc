typedef struct MenuHitRect {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
} MenuHitRect;

int g_gtmenu_cursor_gliding = 0;
extern int g_gtmenu_cursor_target_y;
extern int g_gtmenu_cursor_cur_x;
extern int g_gtmenu_nav_rect_count;
extern int g_gtmenu_cursor_cur_y;
extern int g_gtmenu_cursor_focused_idx;
extern MenuHitRect *g_gtmenu_nav_rects;
extern int g_gtmenu_cursor_target_x;

int cursor_hit_test_rects(int x, int y)
{
    int i;
    int count = g_gtmenu_nav_rect_count;

    g_gtmenu_cursor_cur_x = x;
    g_gtmenu_cursor_cur_y = y;
    g_gtmenu_cursor_target_x = x;
    g_gtmenu_cursor_target_y = y;
    g_gtmenu_cursor_focused_idx = -1;

    for (i = 0; i < count; i++) {
        if (x >= g_gtmenu_nav_rects[i].x && x < g_gtmenu_nav_rects[i].x + g_gtmenu_nav_rects[i].w &&
            y >= g_gtmenu_nav_rects[i].y && y < g_gtmenu_nav_rects[i].y + g_gtmenu_nav_rects[i].h) {
            g_gtmenu_cursor_focused_idx = i;
            g_gtmenu_cursor_gliding = 0;
            return i;
        }
    }
    return -1;
}
