/* Builds a POLY_FT4 textured quad from a screen and a texture rectangle and links it
   into an ordering table. */
typedef struct { short u; unsigned short v; } UvPair;
typedef struct { unsigned short v, pad; } U16Pair;
extern unsigned int *g_gtend_prim_buf_cur;

void add_textured_rect(void *ot, unsigned int xy, unsigned int wh, unsigned int uv0, UvPair duv, U16Pair tpage, U16Pair clut, volatile unsigned int color)
{
    register int x0 __asm__("$12") = (short)xy;
    register int w __asm__("$11") = (short)wh;
    register int u0 __asm__("$7") = (short)uv0;
    register unsigned int xor_mask __asm__("$14");
    register int y0 __asm__("$5");
    register int du __asm__("$13");
    register unsigned int base_color __asm__("$10");
    register int h __asm__("$6");
    register unsigned short tp __asm__("$16");
    register unsigned short cl __asm__("$15");
    register unsigned int *p __asm__("$2");
    register int v0 __asm__("$9");
    register unsigned int dv __asm__("$17");
    register unsigned int ot_next __asm__("$8");

    __asm__("" : "=r"(x0), "=r"(w), "=r"(u0) : "0"(x0), "1"(w), "2"(u0));
    xor_mask = 0x2d000000;
    __asm__("" : "=r"(xor_mask) : "0"(xor_mask));
    y0 = xy >> 16;
    __asm__("" : "=r"(y0) : "0"(y0));
    du = duv.u;
    __asm__("" : "=r"(du) : "0"(du));
    base_color = color;
    __asm__("" : "=r"(base_color) : "0"(base_color));
    h = wh >> 16;
    __asm__("" : "=r"(h) : "0"(h));
    tp = tpage.v;
    __asm__("" : "=r"(tp) : "0"(tp));
    cl = clut.v;
    __asm__("" : "=r"(cl) : "0"(cl));
    p = g_gtend_prim_buf_cur;
    __asm__("" : "=r"(p) : "0"(p));
    v0 = 0;
    __asm__("" : "=r"(v0) : "0"(v0));
    dv = duv.v;
    __asm__("" : "=r"(dv) : "0"(dv));
    g_gtend_prim_buf_cur = p + 10;
    __asm__ volatile(
        "lwl %0, 2(%1)\n\t"
        "swl %2, 2(%1)\n\t"
        "swl %0, 2(%3)"
        : "=&r"(ot_next) : "r"(ot), "r"((unsigned int)p << 8), "r"(p) : "memory");
    {
        unsigned int col;
        int x1;
        int u1;
        register unsigned int c9 __asm__("$3") = 9;
        __asm__("" : "=r"(c9) : "0"(c9));
        col = base_color ^ xor_mask;
        x1 = x0 + w;
        __asm__("" : "=r"(col), "=r"(x1) : "0"(col), "1"(x1));
        ((short *)p)[5] = y0;
        ((short *)p)[9] = y0;
        y0 += h;
        u1 = u0 + du;
        __asm__("" : "=r"(y0), "=r"(u1) : "0"(y0), "1"(u1));
        ((unsigned char *)p)[13] = v0;
        ((unsigned char *)p)[21] = v0;
        v0 += dv;
        ((unsigned char *)p)[3] = c9;
        p[1] = col;
        ((unsigned short *)p)[7] = cl;
        ((unsigned short *)p)[11] = tp;
        ((short *)p)[4] = x0;
        ((short *)p)[8] = x1;
        ((short *)p)[12] = x0;
        ((short *)p)[13] = y0;
        ((short *)p)[16] = x1;
        ((short *)p)[17] = y0;
        ((unsigned char *)p)[12] = u0;
        ((unsigned char *)p)[20] = u1;
        ((unsigned char *)p)[28] = u0;
        ((unsigned char *)p)[29] = v0;
        ((unsigned char *)p)[36] = u1;
        ((unsigned char *)p)[37] = v0;
    }
}
