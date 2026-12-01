#ifdef VERSION_EU
/* Advance of a menu-font character less its kerning step before the next one. */
#include "menu_font.h"

extern MenuFontGlyph k_gtmenu_font0_glyphs[], menuFont24Data[], k_gtmenu_font3_glyphs[];
extern unsigned int *k_gtmenu_font0_kern_rows[], *k_gtmenu_font1_kern_rows[], *k_gtmenu_font3_kern_rows[];

int menu_font_kern_advance_eu(int font, const signed char *pair)
{
    const MenuFontGlyph *glyphs;
    unsigned int **kerning;
    int c;
    unsigned int next;
    unsigned int word, column, shift;

    switch (font) {
    case 1:
        glyphs = menuFont24Data;
        kerning = k_gtmenu_font1_kern_rows;
        break;
    case 0:
        glyphs = k_gtmenu_font0_glyphs;
        kerning = k_gtmenu_font0_kern_rows;
        break;
    case 2:
        glyphs = k_gtmenu_font3_glyphs;
        kerning = k_gtmenu_font3_kern_rows;
        break;
    case 3:
        glyphs = k_gtmenu_font3_glyphs;
        kerning = k_gtmenu_font3_kern_rows;
        break;
    default:
        return 0;
    }

    next = pair[1];
    c = pair[0];
    column = (next >> 3) & 31;
    shift = (next & 7) * 4;
    word = kerning[c][column] >> shift;
    return glyphs[c].advance - (word & 15);
}
#endif
