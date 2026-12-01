#include "font.h"

extern char font0_glyphs[];
extern char font0_kerns[];
extern char font1_glyphs[];
extern char font1_kerns[];
extern char font2_glyphs[];
extern char font2_kerns[];
extern char font3_glyphs[];
extern char font3_kerns[];
extern unsigned short g_gtend_font_base_clut;

extern FontState g_gtend_font;

void font_select(int font)
{
    unsigned short clut = g_gtend_font_base_clut;
    FontState *fs = &g_gtend_font;
    char *glyphs;
    char *kerns;
    int w;

    switch (font) {
    case 0:
        glyphs = font0_glyphs;
        kerns = font0_kerns;
        w = 6;
        break;
    case 1:
        glyphs = font1_glyphs;
        kerns = font1_kerns;
        clut += 0x40;
        w = 8;
        break;
    case 2:
        glyphs = font2_glyphs;
        kerns = font2_kerns;
        clut += 0x80;
        w = 12;
        break;
    case 3:
        glyphs = font3_glyphs;
        kerns = font3_kerns;
        clut += 0xc0;
        w = 24;
        break;
    default:
        return;
    }
    fs->font = font;
    fs->glyphs = glyphs;
    fs->kerns = kerns;
    fs->width = w;
    fs->font_clut = clut;
}
