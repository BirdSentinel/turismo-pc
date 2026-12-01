#ifdef VERSION_EU
extern int g_gtos_eu_font_glyph_spacing;

void font_set_pitch_eu(int pitch)
{
    *(short *)&g_gtos_eu_font_glyph_spacing = pitch;
}
#endif
