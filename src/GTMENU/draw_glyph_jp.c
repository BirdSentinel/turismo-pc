#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libapi.h>

#include "glyph_cache.h"

extern unsigned char *glyph_cache_lookup_gtos(MenuGlyphCache *, unsigned short, int *, int *);
extern void glyph_rasterize_4bpp(unsigned char *, const unsigned short *, int);
extern unsigned int *g_gtmenu_pkt_ptr;

extern void glyph_expand_1bpp_4bpp(unsigned char *, const unsigned short *, unsigned int, int);

#if !defined(VERSION_US) && !defined(VERSION_EU)
void draw_glyph_16_jp(MenuGlyphCache *cache, unsigned short code, P_TAG *ot,
                   unsigned int xy, unsigned int size)
{
    int u, v;
    unsigned char *bitmap;
    POLY_FT4 *p;
    unsigned int uv, texture, color;
    int x, y, w, h, x1, y1;
    unsigned int next, tag;
    int inset;
    int w1;

    bitmap = glyph_cache_lookup_gtos(cache, code, &u, &v);
    if (bitmap)
        glyph_expand_1bpp_4bpp(bitmap, (const unsigned short *)Krom2RawAdd2(code), cache->palette, cache->stride);

    color = cache->color | 0x2c000000;
    x = (short)xy;
    w = size << 16;
    w >>= 16;
    h = (size >> 16) - 1;
    y = xy >> 16;
    w1 = w - 1;
    uv = ((v & 255) << 8) | (u & 255);
    texture = cache->texture;
    texture += (u & 0xf00) << 8;
    texture += (v & 0x100) << 12;
    p = (POLY_FT4 *)g_gtmenu_pkt_ptr;
    g_gtmenu_pkt_ptr = (unsigned int *)(p + 1);
    tag = (unsigned int)p << 8;
    __asm__ volatile("lwl %0, 2(%1)" : "=r"(next) : "r"(ot));
    __asm__ volatile("swl %0, 2(%1)" : : "r"(tag), "r"(ot) : "memory");
    __asm__ volatile("swl %0, 2(%1)" : : "r"(next), "r"(p) : "memory");
    p->clut = texture;
    setlen(p, 9);
    *(unsigned int *)&p->r0 = color;
    p->tpage = texture >> 16;
    inset = cache->inset;
    x1 = x + w1;
    p->y0 = y;
    p->y1 = y;
    y1 = y + h;
    p->x1 = x1;
    p->x2 = x;
    p->y2 = y1;
    p->x3 = x1;
    p->y3 = y1;
    *(unsigned short *)&p->u1 = uv + 15;
    *(unsigned short *)&p->u0 = uv;
    *(unsigned short *)&p->u2 = uv + 0xf00;
    *(unsigned short *)&p->u3 = uv + 0xf0f;
    x += inset;
    p->x0 = x;
}
#endif

#if !defined(VERSION_US) && !defined(VERSION_EU)
void draw_glyph_12_jp(MenuGlyphCache *cache, unsigned short code, P_TAG *ot,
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
    p = (POLY_FT4 *)g_gtmenu_pkt_ptr;
    g_gtmenu_pkt_ptr = (unsigned int *)(p + 1);
    tag = (unsigned int)p << 8;
    __asm__ volatile("lwl %0, 2(%1)" : "=r"(next) : "r"(ot));
    __asm__ volatile("swl %0, 2(%1)" : : "r"(tag), "r"(ot) : "memory");
    __asm__ volatile("swl %0, 2(%1)" : : "r"(next), "r"(p) : "memory");
    p->clut = texture;
    setlen(p, 9);
    *(unsigned int *)&p->r0 = color;
    p->tpage = texture >> 16;
    inset = cache->inset;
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
