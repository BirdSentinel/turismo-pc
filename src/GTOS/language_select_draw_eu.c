#ifdef VERSION_EU
typedef struct { short x, y; } ScreenOffset;
typedef struct { short x0, y0, x1, y1; } __attribute__((aligned(4))) ScreenBox;

extern char g_gtos_lang_select_state_eu[];
extern ScreenOffset g_gtos_lang_cursor_offsets_eu[];
void draw_menu_background(int, int, int, int, int, int);
void *add_draw_mode(unsigned int *, unsigned short);
void *add_rect_f4(unsigned int *, ScreenBox *, unsigned int);

int language_select_draw_eu(unsigned int *ot, int x, int y, int fb_y, int fade)
{
    unsigned int *layer = ot - 8;
    ScreenOffset *offset = &g_gtos_lang_cursor_offsets_eu[g_gtos_lang_select_state_eu[0]];
    ScreenBox rect;
    ScreenBox bounds;
    unsigned int color;
    int ink;

    bounds.x0 = offset->x + x - 2;
    bounds.y0 = offset->y + y - 2;
    bounds.x1 = offset->x + x + 105;
    color = ((fade >> 3) & 255) | (((unsigned int)fade << 6) & 0xff00) |
            (((fade >> 3) & 255) << 16) | 0x02000000;
    ink = fade >> 1;
    bounds.y1 = offset->y + y + 24;

    rect = bounds;
    add_rect_f4(layer, &rect, color);
    add_draw_mode(ot, 0x220);
    draw_menu_background((int)layer, x, y, ink, ink, ink);
    return 0;
}
#endif
