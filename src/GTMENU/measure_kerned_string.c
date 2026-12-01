/* Width of a string in a menu font: each glyph's advance less its kerning against the next character. */
#include "menu_font.h"

int measure_kerned_string(MenuFont *font, char *str)
{
    int total;
    int c;
    MenuFontGlyph *glyphs;
    unsigned int **kerning;

    c = *str;
    glyphs = font->glyphs;
    kerning = font->kerning;
    total = 0;
    while (c != 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
        unsigned int next = *(unsigned char *)++str;
        int word = next >> 3;
        int shift = (next & 7) << 2;
        int kern = (kerning[c][word] >> shift) & 0xf;
        total += glyphs[c].advance - kern + 1;
        c = next;
#else
        unsigned int *row = kerning[c];
        /* kept: the plain form compiles differently; cause not established */
        MenuFontGlyph *glyph = (MenuFontGlyph *)((c << 3) + (int)glyphs);
        int next = *++str;
        int word = next >> 3;
        int shift = (next & 7) << 2;
        c = next;
        total += glyph->advance - ((row[word] >> shift) & 0xf);
#endif
    }
    return total;
}
