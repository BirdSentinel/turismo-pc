typedef struct {
    unsigned short cur_x;
    unsigned short cur_y;
    unsigned char before_flags_padding[4];
    int flags;
} PageCursorState;

extern PageCursorState g_gtmenu_page_cursor_state;

void draw_cached_glyph(unsigned short, void *, unsigned int, unsigned int, int);

void draw_outlined_glyph(unsigned short code, void *ot, unsigned int size, int blend)
{
    short x = g_gtmenu_page_cursor_state.cur_x + 1;
    short y = g_gtmenu_page_cursor_state.cur_y + 1;

    if (g_gtmenu_page_cursor_state.flags & 0x10000) {
        blend = 0;
    }

    draw_cached_glyph(code, ot, (x & 0xffff) | ((unsigned int)y << 16), size, 0);
    draw_cached_glyph(code, ot, (x & 0xffff) | ((unsigned int)(y - 1) << 16), size, blend);
    draw_cached_glyph(code, ot, (x & 0xffff) | ((unsigned int)(y + 1) << 16), size, blend);
    draw_cached_glyph(code, ot, ((x - 1) & 0xffff) | ((unsigned int)y << 16), size, blend);
    draw_cached_glyph(code, ot, ((x + 1) & 0xffff) | ((unsigned int)y << 16), size, blend);
}
