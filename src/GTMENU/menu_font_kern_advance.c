extern unsigned char k_gtmenu_font0_glyphs[];
extern unsigned char k_gtmenu_font0_kern_rows[];
extern unsigned char menuFont24Data[];
extern unsigned char k_gtmenu_font1_kern_rows[];
extern unsigned char k_gtmenu_font3_glyphs[];
extern unsigned char k_gtmenu_font3_kern_rows[];

typedef struct {
    unsigned char bounds[6];
    unsigned char width;
    unsigned char height;
} FontGlyphMetrics;

typedef struct {
    signed char row;
#if defined(VERSION_US) || defined(VERSION_EU)
    signed char position;
#else
    unsigned char shift : 3;
    signed char word : 5;
#endif
} FontGlyphPosition;

static int menu_font_kern_advance(int font, const FontGlyphPosition *glyph)
{
    const FontGlyphMetrics *metrics;
    const unsigned int *const *rows;
    int row;
    unsigned int pixel;

    switch (font) {
    case 1:
        metrics = (const FontGlyphMetrics *)menuFont24Data;
        rows = (const unsigned int *const *)k_gtmenu_font1_kern_rows;
        break;
    case 0:
        metrics = (const FontGlyphMetrics *)k_gtmenu_font0_glyphs;
        rows = (const unsigned int *const *)k_gtmenu_font0_kern_rows;
        break;
    case 2:
        metrics = (const FontGlyphMetrics *)k_gtmenu_font3_glyphs;
        rows = (const unsigned int *const *)k_gtmenu_font3_kern_rows;
        break;
    case 3:
        metrics = (const FontGlyphMetrics *)k_gtmenu_font3_glyphs;
        rows = (const unsigned int *const *)k_gtmenu_font3_kern_rows;
        break;
    default:
        return 0;
    }
#if defined(VERSION_US) || defined(VERSION_EU)
    {
        int position = glyph->position;
        row = glyph->row;
        pixel = rows[row][(position >> 3) & 31] >> ((position & 7) * 4);
    }
#else
    {
        unsigned int position = (unsigned int)((const unsigned char *)glyph)[1] << 24;
        int word = (int)position >> 27;
        int shift = (position >> 22) & 28;
        row = glyph->row;
        pixel = rows[row][word] >> shift;
    }
#endif
    return metrics[row].width - (pixel & 15);
}
