extern char *g_gtmain_ordinal_suffix_table[];
const char g_gtmain_decimal_format[4] = "%d";
void font_set_face();
void font_set_tint();
int font_print_string();
void *draw_rect_poly();
int crt_sprintf_gtos_alias();

/* Draws a car's race position: the rank (car +0x6c9, 1-based) in font 3,
   its ordinal suffix in font 2, and the box behind them. */
void draw_race_position(int ot, int x, int y, short *box, char *car)
{
    int position;
    int suffix;
    char text[32];

    position = car[0x6c9];
    if (position >= 4) {
        suffix = 4;
    } else {
        suffix = position;
    }
    if (position == 0) {
        suffix = 1;
    }
    font_set_tint(0x4080);
    font_set_face(2);
    font_print_string(ot, x + 16, y + 7, g_gtmain_ordinal_suffix_table[suffix - 1]);
    crt_sprintf_gtos_alias(text, g_gtmain_decimal_format, position);
    font_set_face(3);
    font_print_string(ot, x + 3, y, text);
    draw_rect_poly(ot, box, 0);
}
