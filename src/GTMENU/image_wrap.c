typedef struct {
    unsigned short cur_x;
    unsigned short cur_y;
    unsigned char before_flags_padding[4];
    unsigned int flags;
    unsigned char padC[68];
    unsigned short left;
    unsigned short right;
    unsigned char after_font_padding[30];
    unsigned short f72;
} PageCursorState;

typedef struct {
    unsigned short left;
    unsigned short right;
} PageBounds;

extern PageCursorState g_gtmenu_page_cursor_state;
extern PageBounds g_gtmenu_page_default_bounds;

void end_image_wrap(void)
{
    if (g_gtmenu_page_cursor_state.cur_y >= g_gtmenu_page_cursor_state.f72) {
        if (g_gtmenu_page_cursor_state.flags & 0xc0) {
            g_gtmenu_page_cursor_state.flags &= ~0xc0;
            g_gtmenu_page_cursor_state.left = g_gtmenu_page_default_bounds.left;
            g_gtmenu_page_cursor_state.right = g_gtmenu_page_default_bounds.right;
        }
    }
}
