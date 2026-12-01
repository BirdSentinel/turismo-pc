/* Bitmap font: selects one of the four fonts, its glyph and kerning tables,
   CLUT row and character pitch. */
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
extern unsigned short g_gtos_font_base_clut;

typedef struct {
    GlyphInfo *glyphs;
    unsigned int **kerns;
    unsigned short clut;            /* font 0's CLUT; font n's is n rows below */
    unsigned short tpage;
    unsigned int color;
    short origin_x, origin_y;
    void *ot_tail;
    unsigned short active_clut;     /* the selected font's CLUT */
    short font;
    short cursor_x;
    short pitch;                    /* mono cursor advance per glyph */
} FontState;
extern FontState g_gtos_font_state;

void bmp_font_select(int font)
{
    unsigned short clut = g_gtos_font_base_clut;
    FontState *fs = &g_gtos_font_state;
    GlyphInfo *glyphs;
    unsigned int **kerns;
    int pitch;

    switch (font) {
    case 0:
        glyphs = font0_glyphs;
        kerns = font0_kerns;
        pitch = 6;
        break;
    case 1:
        glyphs = font1_glyphs;
        kerns = font1_kerns;
        clut += 0x40;
        pitch = 8;
        break;
    case 2:
        glyphs = font2_glyphs;
        kerns = font2_kerns;
        clut += 0x80;
        pitch = 12;
        break;
    case 3:
        glyphs = font3_glyphs;
        kerns = font3_kerns;
        clut += 0xc0;
        pitch = 24;
        break;
    default:
        return;
    }
    fs->font = font;
    fs->glyphs = glyphs;
    fs->kerns = kerns;
    fs->pitch = pitch;
    fs->active_clut = clut;
}
