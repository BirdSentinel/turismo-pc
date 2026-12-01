typedef struct {
    unsigned short x;
    unsigned short y;
} __attribute__((aligned(4))) TextExtent;

extern short g_gtmenu_page_font_width;
extern unsigned short g_gtmenu_page_font_vmetrics[];

TextExtent measure_text_span(TextExtent a0, char *a1)
{
    int i;
    int w;
    int cw;

    i = 0;
    cw = g_gtmenu_page_font_width;
    w = 0;
    while (a1[i] != 0) {
        if ((unsigned char)a1[i] & 0x80) {
            w += cw;
            i += 2;
        } else {
            w += cw;
            i++;
        }
    }
    a0.x += w;
    a0.y += g_gtmenu_page_font_vmetrics[0] + g_gtmenu_page_font_vmetrics[1];
    return a0;
}
