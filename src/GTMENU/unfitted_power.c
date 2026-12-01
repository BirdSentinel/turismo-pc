extern int g_gtmenu_tune_stats_before;
int garage_get_current_car();
void menu_font_set_color();
void menu_font_draw_text();
void crt_sprintf_gtos_alias();
int crt_strcpy();

#if defined(VERSION_US) || defined(VERSION_EU)
char dash_text[8] = "- - - -";
void menu_font_set_color(int);
int menu_font_measure_text(int, const char *);

void draw_unfitted_power(int ot, int item, short *x, short *y)
{
    short x0 = *x;

    if ((unsigned short)(item - 0x1a) < 0x10) {
        int w;

        menu_font_set_color(0x808080);
        *y += 30;
        w = menu_font_measure_text(0, dash_text);
        *x -= w;
        menu_font_draw_text(ot, *x, *y, dash_text);
        *y += 30;
        w = menu_font_measure_text(0, dash_text);
        *x = x0 - w;
        menu_font_draw_text(ot, *x, *y, dash_text);
    }
}
#else
static const char dash_text[8] = "- - - -";
const char ps_format[8] = "%dps";

void draw_unfitted_power(int ot, int item, short *x, short *y)
{
    int text[4];
    int dst;
    int y0;
    int x0;
    int y1;
    int x1;

    if ((unsigned char)((unsigned int)(item - 0x1a & 0xffff) < 0x10) != 0) {
        menu_font_set_color(0x808080);
        *x += 0x42;
        if (garage_get_current_car() < 0) {
            crt_strcpy((int)&text, (int)dash_text);
            dst = ot;
        } else {
            crt_sprintf_gtos_alias((int)&text, (int)ps_format, *(unsigned short *)&g_gtmenu_tune_stats_before);
            dst = ot;
        }
        y0 = *(unsigned short *)y + 0x1e;
        *y = y0;
        x0 = *x;
        menu_font_draw_text(dst, x0, y0 << 0x10 >> 0x10, (int)&text);
        y1 = *(unsigned short *)y + 0x1e;
        *y = y1;
        x1 = *x;
        menu_font_draw_text(ot, x1, y1 << 0x10 >> 0x10, (int)dash_text);
    }
}
#endif
