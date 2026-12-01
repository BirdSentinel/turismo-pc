/* Text: shortens a string until it is narrower than a width in font 1 and, if it was
   shortened, appends an ellipsis. */
#ifdef VERSION_US
int crt_strlen();
char *crt_strcat(char *, char *);
int font_text_width_spaced_gtos_us();
extern const char ellipsis_text[];

void gtmain_string_truncate_ellipsis(char *str, int width)
{
    int len;
    int cut;

    cut = 0;
    len = crt_strlen(str);
    while (font_text_width_spaced_gtos_us(1, str, 0) >= width && --len >= 0) {
        str[len] = 0;
        cut = 1;
    }
    if (cut) {
        crt_strcat(str, (char *)ellipsis_text);
    }
}
const char ellipsis_text[4] = "...";
const char replay_sector_format[8] = "%d";
#elif defined(VERSION_EU)
int crt_strlen();
int crt_strcat();
int font_text_width_spaced_gtos_us();

void gtmain_string_truncate_ellipsis(char *str, int width)
{
    int len;
    int cut;

    cut = 0;
    len = crt_strlen(str);
    while (font_text_width_spaced_gtos_us(1, str, 0) >= width && --len >= 0) {
        str[len] = 0;
        cut = 1;
    }
    if (cut) {
        crt_strcat(str, "...");
    }
}
#endif
