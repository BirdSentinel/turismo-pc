#ifdef VERSION_US
int font_text_width_spaced(int, char *, int);
int crt_strlen(const char *);
int crt_strcat();

void string_truncate_ellipsis_us(char *str, int width)
{
    int len;
    int truncated;

    truncated = 0;
    len = crt_strlen(str);
    while (font_text_width_spaced(1, str, 0) >= width && --len >= 0) {
        str[len] = '\0';
        truncated = 1;
    }
    if (truncated) {
        crt_strcat(str, "...");
    }
}
#endif
