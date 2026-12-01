typedef struct {
    unsigned short cur_x;
    unsigned char after_cursor_x_padding[6];
    int flags;
    unsigned char padC[68];
    short left;
    short right;
} PageCursorState;

extern PageCursorState g_gtmenu_page_cursor_state;
extern short g_gtmenu_page_line_margins;

int page_align_x(int w)
{
    int res;
    if (g_gtmenu_page_cursor_state.flags & 1) {
        if (w < g_gtmenu_page_cursor_state.right - g_gtmenu_page_cursor_state.left) {
            res = (g_gtmenu_page_cursor_state.left + g_gtmenu_page_cursor_state.right - w) / 2;
        } else {
            res = g_gtmenu_page_line_margins;
        }
    } else {
        if (g_gtmenu_page_cursor_state.cur_x < g_gtmenu_page_cursor_state.right) {
            res = g_gtmenu_page_cursor_state.cur_x;
        } else {
            res = g_gtmenu_page_line_margins;
        }
    }
    return res;
}
