#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libapi.h>

#include "glyph_cache.h"

typedef struct {
    unsigned int flags;
    unsigned char before_glyph_shift_padding[76];
    int glyphOffset;
} MenuGlyphState;

extern char g_gtmenu_page_parse_flags[];
extern unsigned int g_gtmenu_page_cur_text_color;
extern unsigned int *g_gtmenu_pkt_ptr;
extern int get_kanji_vram_cache(void);
extern unsigned char *glyph_cache_lookup_gtos(MenuGlyphCache *, unsigned short, int *, int *);
extern void glyph_expand_1bpp_4bpp(unsigned char *, const unsigned short *, unsigned int, int);

void draw_cached_glyph(unsigned short code, P_TAG *ot, unsigned int xy, unsigned int size, int mode)
{
    int u, v;
    int offset = 0;
    MenuGlyphCache *cache;
    unsigned char *bitmap;
    MenuGlyphState *state;
    unsigned int texture, uv, vpage;
    int command;
    unsigned int color;
    int x, y, w, h, right, bottom, x1, w1, vCoord;
    POLY_FT4 *p;
    POLY_FT4 *vertices;

    cache = (MenuGlyphCache *)get_kanji_vram_cache();
    bitmap = glyph_cache_lookup_gtos(cache, code, &u, &v);
    if (bitmap != 0)
        glyph_expand_1bpp_4bpp(bitmap, (const unsigned short *)Krom2RawAdd2(code), cache->palette, cache->stride);

    state = (MenuGlyphState *)g_gtmenu_page_parse_flags;
    __asm__("" : "=r"(state) : "0"(state));
    if (state->flags & 0x20000)
        offset = state->glyphOffset;

    texture = cache->texture;
    if (mode == 1) {
        command = 0x2e;
        texture &= ~0x600000;
    } else {
        command = 0x2c;
    }

    x = xy << 16;
    x >>= 16;
    w = size << 16;
    w >>= 16;
    h = size >> 16;
    h -= 1;
    color = command << 24;
    y = xy >> 16;
    color |= cache->color;
    w1 = w - 1;
    vCoord = v;
    color &= 0xff000000;
    color |= g_gtmenu_page_cur_text_color;
    uv = (vCoord & 255) << 8;
    vpage = vCoord & 0x100;
    uv |= u & 255;
    texture += (u & 0x1f00) << 8;
    texture += vpage << 12;

    p = (POLY_FT4 *)g_gtmenu_pkt_ptr;
    g_gtmenu_pkt_ptr = (unsigned int *)(p + 1);
    {
        unsigned int ot_next;
        unsigned int _sh = (unsigned int)p << 8;
        __asm__ volatile ("lwl %0, 2(%1)" : "=r"(ot_next) : "r"(ot));
        __asm__ volatile ("swl %0, 2(%1)" : : "r"(_sh), "r"(ot) : "memory");
        __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_next), "r"(p) : "memory");
    }
    setlen(p, 9);
    p->tpage = (int)texture >> 16;
    p->x0 = x + offset;
    vertices = p;
    right = x + w1;
    x1 = right + offset;
    __asm__("" : "=r"(y) : "0"(y));
    vertices->y0 = y;
    vertices->y1 = y;
    bottom = y + h;
    __asm__ volatile ("");
    vertices->x1 = x1;
    *(unsigned short *)&p->u1 = uv + 15;
    *(unsigned short *)&p->u0 = uv;
    /* kept: the plain form compiles differently; cause not established */
    __asm__("" : "=r"(color) : "0"(color));
    __asm__("" : "=r"(color) : "0"(color));
    *(unsigned int *)&p->r0 = color;
    p->clut = texture;
    p->x2 = x;
    p->y2 = bottom;
    p->x3 = right;
    p->y3 = bottom;
    *(unsigned short *)&p->u2 = uv + 0xf00;
    *(unsigned short *)&p->u3 = uv + 0xf0f;
}
