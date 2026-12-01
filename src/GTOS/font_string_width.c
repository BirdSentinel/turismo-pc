typedef struct {
    unsigned char metrics_prefix[6];
    unsigned char adv;
    unsigned char tail_padding;
} GlyphInfo;
extern GlyphInfo font0_glyphs[];
extern unsigned int *font0_kerns[];
extern GlyphInfo font1_glyphs[];
extern unsigned int *font1_kerns[];
extern GlyphInfo font2_glyphs[];
extern unsigned int *font2_kerns[];
extern GlyphInfo font3_glyphs[];
extern unsigned int *font3_kerns[];

int font_string_width_gtos(int font, char *s)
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
    c = *s;
    while (c != 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        int next;
        int idx;
        int shift;
        int kern;
        s++;
        c &= 0xff;
        next = *s;
        idx = ((unsigned char)next) >> 3;
        shift = (next & 7) << 2;
        kern = (kerns[c][idx] >> shift) & 0xf;
#else
        int next = *(signed char *)++s;
        int idx = next >> 3;
        int shift = (next & 7) << 2;
        int kern = (kerns[c][idx] >> shift) & 0xf;
#endif
        width += glyphs[c].adv - kern + 1;
        c = next;
    }
    return width;
}
