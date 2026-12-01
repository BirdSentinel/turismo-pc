/* Glyph cache: places a cache's image at a VRAM area and derives its texture page,
   size in pixels and row stride. */
struct GlyphCache {
    char lead_padding[16];
    short x, y, w, h;               /* the VRAM area */
    unsigned int clut:16;
    unsigned int tp_x:4;            /* texture page word: VRAM x / 64 */
    unsigned int tp_y:1;            /* VRAM y / 256 */
    unsigned int tp_rest:11;
    short cell_x, cell_y, width, height; /* the next free cell and the image's size, in pixels */
    char before_stride_padding[8];
    short stride;                   /* the image's row, in words */
};
struct GlyphRect { unsigned short x, y, w, h; };

void glyph_cache_set_rect_gtos(struct GlyphCache *cache, struct GlyphRect *rect)
{
    unsigned short x = rect->x;
    unsigned short y = rect->y;
    unsigned short w = rect->w;
    unsigned short h = rect->h;
    cache->cell_x = 0;
    cache->cell_y = 0;
    w &= 0xfffe;
    cache->w = w;
    cache->x = x;
    cache->y = y;
    cache->h = h;
    cache->width = w << 2;
    cache->height = h;
    cache->tp_x = x >> 6;
    cache->tp_y = y >> 8;
    cache->stride = (short)w >> 1;
}
