#ifndef GTMAIN_TEXTURE_CACHE_H
#define GTMAIN_TEXTURE_CACHE_H

/* A kanji glyph cache: a binary tree of 16x16 character cells drawn into a 4bpp
   image that glyph_cache_flush uploads to the VRAM area. The tree's entries come
   from pool; the image follows the record. */
struct TextureCache {
    unsigned char *pixels;
    unsigned char *entries;
    unsigned char *root;
    unsigned char *next;            /* the next free entry */
    short x, y, w, h;               /* the VRAM area */
    unsigned short clut, tpage;
    short cell_x, cell_y, width, height; /* the next free cell and the image's size, in pixels */
    unsigned int color;
    int palette;                    /* two 4bpp pixel values, in bits 0-3 and 16-19 */
    short stride;                   /* the image's row, in words */
    short inset;                    /* added to a drawn glyph's left x */
    unsigned char pool[2048];
};

extern struct TextureCache g_gtmain_text_glyph_cache;

void glyph_cache_reset(struct TextureCache *cache);

#endif
