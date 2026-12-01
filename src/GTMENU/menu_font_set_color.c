/* Sets the colour (0xBBGGRR) of both menu fonts, scaled by the text brightness in tenths. */
extern int g_gtmenu_text_brightness_scale;
extern unsigned int g_gtmenu_kanji_font_rgb;
extern unsigned int g_gtmenu_ascii_font_color;

void menu_font_set_color(int color)
{
    int scale = g_gtmenu_text_brightness_scale;
    int r, g, b;
    unsigned char rc, gc, bc;
    unsigned int rgb;

    r = (color & 0xff) * 10;
    r *= scale;
    g = (((unsigned int)color >> 8) & 0xff) * 10;
    g *= scale;
    b = (((unsigned int)color >> 16) & 0xff) * 10;
    b *= scale;
    rc = r / 100;
    gc = g / 100;
    bc = b / 100;
    rgb = (rc | (gc << 8) | (bc << 16)) << 8;
    /* kept: swl at byte 2 writes bytes 0..2, the colour, and leaves the primitive code in byte 3; no C form found emits it */
    __asm__ ("swl %1, 0(%2)" : "=m"(*((unsigned char *)&g_gtmenu_ascii_font_color + 2)) : "r"(rgb), "r"((unsigned char *)&g_gtmenu_ascii_font_color + 2));
    __asm__ ("swl %1, 0(%2)" : "=m"(*((unsigned char *)&g_gtmenu_kanji_font_rgb + 2)) : "r"(rgb), "r"((unsigned char *)&g_gtmenu_kanji_font_rgb + 2));
}
