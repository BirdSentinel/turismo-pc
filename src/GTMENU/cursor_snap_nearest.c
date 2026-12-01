typedef struct MenuHitRect {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
} MenuHitRect;

extern int g_gtmenu_nav_rect_count;
extern MenuHitRect *g_gtmenu_nav_rects;
extern int g_gtmenu_cursor_gliding;
extern void cursor_snap_to_rect(int);

int cursor_snap_nearest_rect(int x, int y)
{
    int best = -1;
    int closest = 0x10000;
    int count = g_gtmenu_nav_rect_count;
    int i;
    for (i = 0; i < count; i++) {
        int cx = g_gtmenu_nav_rects[i].x + g_gtmenu_nav_rects[i].w / 2;
        int cy = g_gtmenu_nav_rects[i].y + g_gtmenu_nav_rects[i].h / 2;
        int dx, dy, m, d;
        /* kept: the plain form compiles differently */
        __asm__ volatile("");
        dx = x - cx;
        dy = y - cy;
        if (dx < 0) dx = -dx;
        if (dy < 0) dy = -dy;
        m = dx;
        if (dy < dx) m = dy;
        d = dx + dy - (m >> 1);
        if (d < closest) {
            best = i;
            closest = d;
        }
    }
    /* kept: the plain form compiles differently; cause not established */
    __asm__("" : : "r"(x));
    if (best == -1) {
        return -1;
    }
    cursor_snap_to_rect(best);
    g_gtmenu_cursor_gliding = 0;
    return best;
}
