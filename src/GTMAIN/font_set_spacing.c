extern int g_gtmain_font_glyph_width;

void font_set_spacing(int spacing)
{
    *(short *)&g_gtmain_font_glyph_width = spacing;
}
