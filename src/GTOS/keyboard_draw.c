typedef union {
    struct { short x0, y0, x1, y1; } s;
    unsigned int w[2];
} EditRect;

struct Edit {
    signed char pos;
    char pad[3];
    char *str;
    unsigned short width, count;
    unsigned char column;
    signed char row;
};

extern char g_gtmain_kb_measure_char_buf[];
#if defined(VERSION_US)
extern char g_gtmain_us_str_end_menu_base[];
#elif defined(VERSION_EU)
extern char g_gtmain_eu_str_end_menu_base[];
#else
extern char k_gtmain_ui_end_label[];
#endif
int pack_gray_rgb(int);
int menu_pulse_channel(int, int);
int keyboard_grid_char(signed char, signed char);
void keyboard_draw_field_var(int, struct Edit *, int, int, int);
void keyboard_draw_field_fixed(int, struct Edit *, int, int, int);
void *add_draw_mode(unsigned int *, unsigned short);
void *add_rect_f4(unsigned int *, unsigned int *, unsigned int);
void bmp_font_select(int);
void font_set_code(int);
void bmp_font_set_color(unsigned int);
int font_string_width_gtos(int, char *);
int bmp_font_draw_string(int, int, int, int);

void keyboard_draw(int ot, struct Edit *edit, int x, int y, int shade)
{
    EditRect rect;
    EditRect bounds;
    int width;
    short y1;
    short endX, endY;
    int rowOffset, colOffset;
    int row, column, count, cy;

#if defined(VERSION_US)
    width = font_string_width_gtos(2, g_gtmain_us_str_end_menu_base);
#elif defined(VERSION_EU)
    width = font_string_width_gtos(2, g_gtmain_eu_str_end_menu_base);
#else
    width = font_string_width_gtos(2, k_gtmain_ui_end_label);
#endif
    {
        int half = width >> 1;
        half -= 128;
        endX = x - half;
    }
    font_set_code(0);
    bmp_font_set_color(pack_gray_rgb(shade >> 1));
    endY = y + 141;
    if (edit->width) {
        keyboard_draw_field_var(ot, edit, x + 128, y, shade);
    } else {
        keyboard_draw_field_fixed(ot, edit, x + 128, y, shade);
    }
    row = edit->row;
    if (row >= 6) {
        short x0, x1;
        x0 = endX - 2;
        x1 = endX + width + 1;
        y1 = endY + 18;
        bounds.s.x0 = x0;
        bounds.s.x1 = x1;
        bounds.s.y0 = endY;
        bounds.s.y1 = y1;
    } else {
        int left;
        rowOffset = row * 17 + 36;
        left = (int)((unsigned int)edit->column << 24) >> 20;
        cy = y + rowOffset;
        bounds.s.x0 = x + left - 4;
        bounds.s.y0 = cy;
        left = (int)((unsigned int)edit->column << 24) >> 20;
        bounds.s.x1 = x + left + 14;
        bounds.s.y1 = cy + 18;
    }
    rect = bounds;
    add_rect_f4((unsigned int *)ot, rect.w, (menu_pulse_channel(2, shade) & 0xff) | 0x3000000);
    add_draw_mode((unsigned int *)ot, 544);
    bmp_font_select(2);
    for (row = 0; row < 6; row++) {
        int keyY;
        rowOffset = row * 17 + 36;
        keyY = y + rowOffset;
        count = row == 5 ? 15 : 16;
        for (column = 0; column < count; column++) {
            int w;
            int scaledY;
            colOffset = column * 16 + 4;
            g_gtmain_kb_measure_char_buf[0] = keyboard_grid_char(column, row);
            scaledY = (unsigned int)keyY << 16;
            w = font_string_width_gtos(2, g_gtmain_kb_measure_char_buf);
            bmp_font_draw_string(ot, x + colOffset - (w >> 1),
                          scaledY >> 16, (int)g_gtmain_kb_measure_char_buf);
        }
    }
    y1 = endY;
#if defined(VERSION_US)
    bmp_font_draw_string(ot, endX, y1, (int)g_gtmain_us_str_end_menu_base);
#elif defined(VERSION_EU)
    bmp_font_draw_string(ot, endX, y1, (int)g_gtmain_eu_str_end_menu_base);
#else
    bmp_font_draw_string(ot, endX, y1, (int)k_gtmain_ui_end_label);
#endif
}
