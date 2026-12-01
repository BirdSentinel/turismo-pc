#ifdef VERSION_EU
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libapi.h>

typedef struct GlyphCache {
    unsigned char *pixels;
    int entry_pool;
    void *root, *next;
    short uBase;
    unsigned char vBase;
    char after_vbase_padding[5];
    unsigned int texture;
    short x, y, width, height;
    unsigned int color;
    int clut_palette;
    short stride, inset;
} GlyphCache;

extern unsigned char *glyph_cache_lookup_gtos(GlyphCache *, unsigned short, int *, int *);
extern void glyph_rasterize_4bpp(unsigned char *, const unsigned short *, int);
extern unsigned int *g_gtmain_eu_gpu_prim_cursor;

void glyph_cache_draw_kanji_eu(GlyphCache *cache, unsigned short code, P_TAG *ot,
                   unsigned int xy, unsigned int size)
{
    int u, v;
    unsigned char *bitmap;
    POLY_FT4 *p;
    unsigned int uv, texture, color;
    int x, y, w, h;
    unsigned int next, tag;
    int inset;

    bitmap = glyph_cache_lookup_gtos(cache, code, &u, &v);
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
    p = (POLY_FT4 *)g_gtmain_eu_gpu_prim_cursor;
    g_gtmain_eu_gpu_prim_cursor = (unsigned int *)(p + 1);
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
#ifdef VERSION_EU
asm("\t.globl\tglyph_cache_draw_kanji\nglyph_cache_draw_kanji = glyph_cache_draw_kanji_eu\n");
#endif
#endif
