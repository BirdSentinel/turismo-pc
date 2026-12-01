/* Text width with extra spacing: the font's width of the string plus spacing - 1 pixels per character. */
int font_string_width();

int font_text_width_spaced_gtos_us(int face, char *text, int spacing)
{
    int len;
    char *p;

    len = 0;
    if (*text != 0) {
        p = text;
        do {
            ++p;
            ++len;
        } while (*p != 0);
    }
    return font_string_width(face, text) + len * (spacing - 1);
}
asm("\t.globl\tfont_text_width_spaced\nfont_text_width_spaced = font_text_width_spaced_gtos_us\n");
