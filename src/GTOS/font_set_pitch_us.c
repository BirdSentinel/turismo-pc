#ifdef VERSION_US
extern int g_gtos_us_font_glyph_spacing;

void font_set_pitch_us(int pitch)
{
    *(short *)&g_gtos_us_font_glyph_spacing = pitch;
}
#endif
