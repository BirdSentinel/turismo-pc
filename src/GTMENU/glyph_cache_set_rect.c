/* Give a kanji glyph cache its VRAM area: the area's origin and size, the texture page that
   holds it, and its width in 4-bit texels. */

/* MenuGlyphCache's layout, with the VRAM area at 0x10 and the texture page bits of texture. */
struct GlyphCacheArea {
    char lead_padding[16];
    short uBase, vBase, area_w, area_h;
    unsigned int texture_lo:16;
    unsigned int tpage_x:4;
    unsigned int tpage_y:1;
    unsigned int texture_hi:11;
    short x, y, width, height;
    char before_stride_padding[8];
    short stride;
};
struct VramArea { unsigned short x, y, w, h; };

void glyph_cache_set_rect(struct GlyphCacheArea *cache, struct VramArea *area)
{
    unsigned short x = area->x;
    unsigned short y = area->y;
    unsigned short w = area->w;
    unsigned short h = area->h;
    cache->x = 0;
    cache->y = 0;
    w &= 0xfffe;
    cache->area_w = w;
    cache->uBase = x;
    cache->vBase = y;
    cache->area_h = h;
    cache->width = w << 2;
    cache->height = h;
    cache->tpage_x = x >> 6;
    cache->tpage_y = y >> 8;
    cache->stride = (short)w >> 1;
}
