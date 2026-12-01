/* Sprite drawing: one TextureSprite scaled by scale/128 as a POLY_FT4. */
#include "texture_sprite.h"
extern struct PolyFT4 *g_gtmain_prim_alloc_ptr;

void draw_sprite_scaled(TextureSprite *sprite, char *ot, int x, int y, unsigned char shade_in, int scale)
{
    int w = (scale * sprite->w) >> 7;
    unsigned int uv = sprite->uvclut;
    int h = (scale * sprite->h) >> 7;
    struct PolyFT4 **pp = &g_gtmain_prim_alloc_ptr;
    struct PolyFT4 *p = *pp;
    unsigned int shade = shade_in;
    unsigned int u0, v0;
    register unsigned int ot_next __asm__("$2");
    register unsigned int p8 __asm__("$3");

    p->tag = 0x09000000;
    p->code = shade | (shade << 8) | (shade << 16) | 0x2c000000;
    p->x0 = x;
    p->y0 = y;
    p->y1 = y;
    p->x2 = x;
    p->uv0 = uv;
    x += w;
    p->x1 = x;
    p->x3 = x;
    u0 = uv & 0xff;
    v0 = (uv >> 8) & 0xff;
    y += h;
    p->y2 = y;
    p->y3 = y;
    p->uv1 = ((u0 + sprite->w - 1) & 0xff) | (v0 << 8) | (sprite->tpage << 16);
    p->uv2 = u0 | (((v0 + sprite->h - 1) & 0xff) << 8);
    p->uv3 = ((u0 + sprite->w - 1) & 0xff) | (((v0 + sprite->h - 1) & 0xff) << 8);
    p8 = (unsigned int)p << 8;
    __asm__ volatile (
        "lwl %0, 0(%1)\n\t"
        "swl %2, 2(%3)\n\t"
        "swl %0, 2(%4)"
        : "=r"(ot_next)
        : "r"(ot + 2), "r"(p8), "r"(ot), "r"(p)
        : "memory"
    );
    *pp = p + 1;
}
