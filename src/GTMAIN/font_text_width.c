/* Menu font: width of a string as the sum of its glyphs' advances. */
#include "font_glyph.h"

extern struct FontGlyph k_gtmain_ui_font_glyphs[82];

int font_text_width(unsigned char *text)
{
    int w = 0;
    unsigned char c = *text++;
    if (c != 0) {
        struct FontGlyph *tbl = k_gtmain_ui_font_glyphs;
        do {
            w += tbl[c].adv;
            c = *text++;
        } while (c != 0);
    }
    return w;
}
