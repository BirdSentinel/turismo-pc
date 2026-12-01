unsigned short jis_to_sjis(unsigned short a0)
{
    unsigned int hi, lo, res;
    if (a0 == 0x2d7f) {
        return 0x877f;
    }
    hi = a0 >> 8;
    res = ((hi + 33) << 7) ^ 0xa000;
    lo = a0 & 0xff;
    if ((hi & 1) == 0) {
        res -= 2;
    } else {
        res -= (lo < 96);
        res += 32;
    }
    return (unsigned short)(res + lo);
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libapi.h>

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
    unsigned int clut_palette;
    short stride, inset;
} MenuGlyphCache;

extern int glyph_cache_lookup();
extern void glyph_rasterize_4bpp(unsigned char *, const unsigned short *, int);
extern unsigned int *g_gtmain_prim_alloc_ptr;

int glyph_cache_draw_kanji(MenuGlyphCache *cache, unsigned short code, P_TAG *ot,
                  unsigned int xy, unsigned int size)
{
    int u, v;
    unsigned char *bitmap;
    POLY_FT4 *p;
    unsigned int uv, texture, color;
    int x, y, w, h;
    unsigned int next, tag;
    int inset;

    bitmap = (unsigned char *)glyph_cache_lookup(cache, code, &u, &v);
    if (bitmap)
        glyph_rasterize_4bpp(bitmap, (const unsigned short *)Krom2RawAdd2(code), cache->stride);

    color = cache->color | 0x2c000000;
    x = (short)xy;
    w = (short)size;
    y = xy >> 16;
    h = size >> 16;
    uv = ((v & 255) << 8) | (u & 255);
    texture = cache->texture;
    texture += (u & 0xf00) << 8;
    texture += (v & 0x100) << 12;
    p = (POLY_FT4 *)g_gtmain_prim_alloc_ptr;
    g_gtmain_prim_alloc_ptr = (unsigned int *)(p + 1);
    tag = (unsigned int)p << 8;
    __asm__ volatile("lwl %0, 2(%1)" : "=r"(next) : "r"(ot));
    __asm__ volatile("swl %0, 2(%1)" : : "r"(tag), "r"(ot) : "memory");
    __asm__ volatile("swl %0, 2(%1)" : : "r"(next), "r"(p) : "memory");
    p->clut = texture;
    setlen(p, 9);
    *(unsigned int *)&p->r0 = color;
    p->tpage = texture >> 16;
    inset = (unsigned short)cache->inset;
    w = x + (short)size;
    p->y0 = y;
    p->y1 = y;
    p->x1 = w;
    p->x2 = x;
    p->y2 = y + h;
    p->x3 = w;
    p->y3 = y + h;
    *(unsigned short *)&p->u1 = uv + 12;
    *(unsigned short *)&p->u0 = uv;
    *(unsigned short *)&p->u2 = uv + 0xc00;
    *(unsigned short *)&p->u3 = uv + 0xc0c;
    x += inset;
    p->x0 = x;
}
#endif
asm("\t.globl\tjis_to_sjis_gtos\njis_to_sjis_gtos = jis_to_sjis\n");
