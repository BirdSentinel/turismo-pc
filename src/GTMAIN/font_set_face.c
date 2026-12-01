/* Selects one of the four race fonts (race_font.h): its glyph metrics, kerning
 * table, texture page and cell width. */
extern char k_gtmain_font0_glyph_metrics[];
extern char k_gtmain_font0_kern_table[];
extern char k_gtmain_font1_glyph_metrics[];
extern char k_gtmain_font1_kern_table[];
extern char k_gtmain_font2_glyph_metrics[];
extern char k_gtmain_font2_kern_table[];
extern char k_gtmain_font3_glyph_metrics[];
extern char k_gtmain_font3_kern_table[];
extern unsigned short g_gtmain_font_base_tpage;

typedef struct {
    char *glyphs;
    char *kerns;
    unsigned short base_clut;
    short base_tpage;
    int sprite_color;
    int origin_xy;
    int ot_link;
    unsigned short tpage;
    short font;
    short mono_cursor_x;
    short pitch;                /* the face's glyph cell width */
} FontState;
extern FontState g_gtmain_font_state;

void font_set_face(int font)
{
    unsigned short tpage = g_gtmain_font_base_tpage;
    FontState *fs = &g_gtmain_font_state;
    char *glyphs;
    char *kerns;
    int pitch;

    switch (font) {
    case 0:
        glyphs = k_gtmain_font0_glyph_metrics;
        kerns = k_gtmain_font0_kern_table;
        pitch = 6;
        break;
    case 1:
        glyphs = k_gtmain_font1_glyph_metrics;
        kerns = k_gtmain_font1_kern_table;
        tpage += 0x40;
        pitch = 8;
        break;
    case 2:
        glyphs = k_gtmain_font2_glyph_metrics;
        kerns = k_gtmain_font2_kern_table;
        tpage += 0x80;
        pitch = 12;
        break;
    case 3:
        glyphs = k_gtmain_font3_glyph_metrics;
        kerns = k_gtmain_font3_kern_table;
        tpage += 0xc0;
        pitch = 24;
        break;
    default:
        return;
    }
    fs->font = font;
    fs->glyphs = glyphs;
    fs->kerns = kerns;
    fs->pitch = pitch;
    fs->tpage = tpage;
}
asm("\t.globl\tbmp_font_select\nbmp_font_select = font_set_face\n");
