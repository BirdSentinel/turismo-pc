#ifndef GTMENU_GLYPH_CACHE_H
#define GTMENU_GLYPH_CACHE_H

/* A cache of kanji glyphs expanded into a VRAM texture, and the colour they are drawn in. */
typedef struct MenuGlyphCache {
    unsigned char *pixels;
    int entry_pool;
    void *root, *next;
    short uBase;
    unsigned char vBase;
    char after_vbase_padding[5];
    unsigned int texture;
    short x, y, width, height;
    unsigned int color;
    unsigned int palette;   /* CLUT index of set glyph bits in bits 0-3, of clear ones in bits 16-19 */
    short stride;
    unsigned short inset;
} MenuGlyphCache;

#endif
