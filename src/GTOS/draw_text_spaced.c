/* Text drawing: each character centred in a cell of fixed pitch. */
const char char_text[2] = " ";
int font_string_width_gtos(int, char *);
void bmp_font_draw_string(int, int, int, char *);

void draw_text_spaced(int ot, int x, int y, char *text, int pitch, int font)
{
    char *buf = (char *)char_text;
    while (1) {
        char c = *text;
        int w;
        if (c == 0) {
            break;
        }
        *buf = c;
        text++;
        w = font_string_width_gtos(font, buf);
        bmp_font_draw_string(ot, x + ((pitch - w) >> 1), y, buf);
        x += pitch;
    }
}
