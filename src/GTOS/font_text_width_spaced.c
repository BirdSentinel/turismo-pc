/* Bitmap font: width of a string drawn with extra spacing between characters. */
int font_string_width_gtos();

int font_text_width_spaced(int font, char *str, int spacing)
{
    int len;
    char *p;

    len = 0;
    if (*str != 0) {
        p = str;
        do {
            ++p;
            ++len;
        } while (*p != 0);
    }
    return font_string_width_gtos(font, str) + len * (spacing - 1);
}
