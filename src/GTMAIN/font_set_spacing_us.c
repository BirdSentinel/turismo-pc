#ifdef VERSION_US
extern int g_gtmain_us_font_glyph_spacing;

void font_set_spacing_us(int spacing)
{
    *(short *)&g_gtmain_us_font_glyph_spacing = spacing;
}
#endif
