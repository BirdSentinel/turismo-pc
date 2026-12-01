/* Store a page image's name and VRAM position in the next slot of the 32-slot ring. */
extern signed char g_gtmenu_cursor_history_idx;
void cursor_history_set(int, int, int, int);

static void cursor_history_push(int name, int x, int y)
{
    cursor_history_set(g_gtmenu_cursor_history_idx, name, x, y);
    g_gtmenu_cursor_history_idx++;
    if (g_gtmenu_cursor_history_idx >= 32) {
        g_gtmenu_cursor_history_idx = 0;
    }
}
