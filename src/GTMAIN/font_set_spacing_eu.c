#ifdef VERSION_EU
extern int g_gtmain_eu_font_glyph_spacing;

void font_set_spacing_eu(int spacing)
{
    *(short *)&g_gtmain_eu_font_glyph_spacing = spacing;
}
#endif
