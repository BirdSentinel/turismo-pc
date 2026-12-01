int menu_palette_color(int, int);
int pack_gray_rgb(int);
int menu_pulse_channel(int, int);
int numeric_text_width(int, char *);
void draw_numeric_text(int, int, int, unsigned char *, int);
int draw_text_kerned(int, int, int, int, int);
int font_text_width_spaced(int, int, int);
void format_signed_byte(int, int);
void bmp_font_set_color(unsigned int);

void gauge_draw_labeled_value(int screen, int label, int x, int y, int number, int brightness, int highlight)
{
    char digits[8];
    int color;
    int width;

    if (highlight) {
        color = menu_palette_color(6, menu_pulse_channel(0, brightness >> 1));
    } else {
        color = menu_palette_color(6, brightness >> 1);
    }
    bmp_font_set_color(color);
#if defined(VERSION_US) || defined(VERSION_EU)
    draw_text_kerned(screen, x - (font_text_width_spaced(1, label, 0) >> 1) - 12, y, label, 0);
#else
    draw_text_kerned(screen, x - (font_text_width_spaced(1, label, 0) >> 1), y, label, 0);
#endif
    bmp_font_set_color(pack_gray_rgb(brightness >> 1));
    format_signed_byte(number, (int)digits);
    width = numeric_text_width(1, digits) - 54;
    draw_numeric_text(screen, x - width, y, (unsigned char *)digits, 1);
}
