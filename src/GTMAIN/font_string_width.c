typedef struct {
    unsigned char metrics_prefix[6];
    unsigned char adv;
    unsigned char tail_padding;
} GlyphInfo;
extern GlyphInfo k_gtmain_font0_glyph_metrics[];
extern unsigned int *k_gtmain_font0_kern_table[];
extern GlyphInfo k_gtmain_font1_glyph_metrics[];
extern unsigned int *k_gtmain_font1_kern_table[];
extern GlyphInfo k_gtmain_font2_glyph_metrics[];
extern unsigned int *k_gtmain_font2_kern_table[];
extern GlyphInfo k_gtmain_font3_glyph_metrics[];
extern unsigned int *k_gtmain_font3_kern_table[];

int font_string_width(int font, char *s)
{
    GlyphInfo *glyphs;
    unsigned int **kerns;
    int width;
    int c;

    switch (font) {
    case 0:
        glyphs = k_gtmain_font0_glyph_metrics;
        kerns = k_gtmain_font0_kern_table;
        break;
    case 1:
        glyphs = k_gtmain_font1_glyph_metrics;
        kerns = k_gtmain_font1_kern_table;
        break;
    case 2:
        glyphs = k_gtmain_font2_glyph_metrics;
        kerns = k_gtmain_font2_kern_table;
        break;
    case 3:
        glyphs = k_gtmain_font3_glyph_metrics;
        kerns = k_gtmain_font3_kern_table;
        break;
    default:
        return 0;
    }
    width = 0;
    c = *s;
    while (c != 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        int next, idx, shift, kern;

        ++s;
        c = (unsigned char)c;
        next = *s;
        idx = (unsigned char)next >> 3;
        shift = (next & 7) << 2;
        kern = (kerns[c][idx] >> shift) & 0xf;
        width += glyphs[c].adv - kern + 1;
        c = next;
#else
        int next = *(signed char *)++s;
        int idx = next >> 3;
        int shift = (next & 7) << 2;
        int kern = (kerns[c][idx] >> shift) & 0xf;
        width += glyphs[c].adv - kern + 1;
        c = next;
#endif
    }
    return width;
}
asm("\t.globl\tfont_string_width_gtos\nfont_string_width_gtos = font_string_width\n");
