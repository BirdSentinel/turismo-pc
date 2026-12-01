/* Width in pixels of a string in one of the four fonts: each glyph's advance
   less the kerning against the next character, plus one pixel between glyphs. */

/* A glyph: atlas u, v, sprite w, h, then y offset and advance in bytes 5 and 6.
   Each kerning row holds a 4-bit value per following character. */
typedef struct {
    unsigned char u, v, w, h;
    unsigned char before_y_ofs_padding;
    unsigned char y_ofs;
    unsigned char adv;
    unsigned char after_adv_padding;
} GlyphInfo;
extern GlyphInfo font0_glyphs[];
extern unsigned int *font0_kerns[];
extern GlyphInfo font1_glyphs[];
extern unsigned int *font1_kerns[];
extern GlyphInfo font2_glyphs[];
extern unsigned int *font2_kerns[];
extern GlyphInfo font3_glyphs[];
extern unsigned int *font3_kerns[];

int font_measure_string_gtend(int font, char *str)
{
    GlyphInfo *glyphs;
    unsigned int **kerns;
    int width;
    int c;

    switch (font) {
    case 0:
        glyphs = font0_glyphs;
        kerns = font0_kerns;
        break;
    case 1:
        glyphs = font1_glyphs;
        kerns = font1_kerns;
        break;
    case 2:
        glyphs = font2_glyphs;
        kerns = font2_kerns;
        break;
    case 3:
        glyphs = font3_glyphs;
        kerns = font3_kerns;
        break;
    default:
        return 0;
    }
    width = 0;
    c = *str;
    while (c != 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        int next;
        int idx;
        int shift;
        int kern;
        str++;
        c &= 0xff;
        next = *str;
        idx = ((unsigned char)next) >> 3;
        shift = (next & 7) << 2;
        kern = (kerns[c][idx] >> shift) & 0xf;
#else
        int next = *(signed char *)++str;
        int idx = next >> 3;
        int shift = (next & 7) << 2;
        int kern = (kerns[c][idx] >> shift) & 0xf;
#endif
        width += glyphs[c].adv - kern + 1;
        c = next;
    }
    return width;
}
