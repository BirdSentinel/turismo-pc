/* Menu bitmap fonts: glyph metrics and the state of a loaded font page. */
#ifndef MENU_FONT_H
#define MENU_FONT_H

/* One entry of a font's glyph table, indexed by character code. */
typedef struct {
    unsigned short uv;
    unsigned char w, h;         /* sprite size; h 0: no glyph */
    unsigned char dx, dy;       /* sprite offset from the pen */
    unsigned char advance;
    unsigned char tail_align;
} MenuFontGlyph;

/* A glyph read as two words: h << 24 | w << 16 | uv, advance << 16 | dy << 8 | dx. */
typedef struct {
    unsigned int uvSize;
    unsigned int offset;
} MenuFontGlyphWords;

/*
 * Font state.  kerning[c] holds 32 words of 4-bit steps, one per following
 * character c2 at word c2 >> 3, bits (c2 & 7) * 4.
 */
typedef struct MenuFont {
    MenuFontGlyph *glyphs;
    unsigned int **kerning;
    unsigned short base_clut;
    unsigned short tpage;
    unsigned int color;         /* sprite r, g, b and GPU code */
    short x, y;                 /* pen */
    void *ot;                   /* OT entry, then the last glyph linked after it */
    unsigned short clut;
    short id;                   /* selected font 0..3 */
    short cursor;
    short height;
} MenuFont;

void font_add_tpage(MenuFont *font, unsigned int *ot);

#endif
