struct TexturedQuad {
    unsigned int tag;
    unsigned int rgb_code;
    short x0, y0;
    unsigned char u0, v0;
    short clut;
    short x1, y1;
    unsigned char u1, v1;
    short tpage;
    short x2, y2;
    unsigned char u2, v2;
    short bottom_left_padding;
    short x3, y3;
    unsigned char u3, v3;
    short bottom_right_padding;
};

static struct TexturedQuad *emit_hud_textured_quad(unsigned int *ot, struct TexturedQuad *poly, int x, int y, int u, int v)
{
    int u1, v2;
    unsigned int p8;
    poly->tag = 0x09000000;
    poly->rgb_code = 0x2c808080;
    poly->x0 = x;
    poly->y0 = y;
    poly->x1 = x + 144;
    poly->y1 = y;
    poly->x2 = x;
    poly->y2 = y + 24;
    poly->x3 = x + 144;
    poly->y3 = y + 24;
    poly->clut = 16340;
    poly->tpage = 5;
    u1 = u - 112;
    poly->v0 = v;
    poly->v1 = v;
    v2 = v + 24;
    poly->u1 = u1;
    poly->u3 = u1;
    p8 = (unsigned int)poly << 8;
    poly->u0 = u;
    poly->u2 = u;
    poly->v2 = v2;
    poly->v3 = v2;
    {
        register unsigned int ot_next __asm__("$3");
        __asm__ volatile (
            "lwl %0, 2(%1)\n\t"
            "swl %2, 2(%1)\n\t"
            "swl %0, 2(%3)"
            : "=&r"(ot_next)
            : "r"(ot), "r"(p8), "r"(poly)
            : "memory");
    }
    return poly + 1;
}
