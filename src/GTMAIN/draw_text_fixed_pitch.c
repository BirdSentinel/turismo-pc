extern const char glyph_text[];
int font_string_width(int, char *);
extern int font_print_string();
void draw_text_fixed_pitch(int a0, int a1, int a2, char *a3, int a4, int a5)
{
    char *buf = (char *)glyph_text;
    while (1) {
        char c = *a3;
        int w;
        if (c == 0) {
            break;
        }
        *buf = c;
        a3++;
        w = font_string_width(a5, buf);
        font_print_string(a0, a1 + ((a4 - w) >> 1), a2, buf);
        a1 += a4;
    }
}
