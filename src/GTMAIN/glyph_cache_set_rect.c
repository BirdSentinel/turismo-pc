/* struct TextureCache (texture_cache.h) with clut and tpage as one word: the
   tpage stores compile to read-modify-writes of that word. */
struct Tex {
    char before_rect_padding[16];
    short x, y, w, h;
    unsigned int tp_lo:16;
    unsigned int tp_x:4;
    unsigned int tp_y:1;
    unsigned int tp_hi:11;
    short ox, oy, cw, ch;
    char before_half_w_padding[8];
    short half_w;
};
struct Rect { unsigned short x, y, w, h; };

void glyph_cache_set_rect(struct Tex *cache, struct Rect *rect)
{
    unsigned short x = rect->x;
    unsigned short y = rect->y;
    unsigned short w = rect->w;
    unsigned short h = rect->h;
    cache->ox = 0;
    cache->oy = 0;
    w &= 0xfffe;
    cache->w = w;
    cache->x = x;
    cache->y = y;
    cache->h = h;
    cache->cw = w << 2;
    cache->ch = h;
    cache->tp_x = x >> 6;
    cache->tp_y = y >> 8;
    cache->half_w = (short)w >> 1;
}
asm("\t.globl\tglyph_cache_set_rect_gtos\nglyph_cache_set_rect_gtos = glyph_cache_set_rect\n");
