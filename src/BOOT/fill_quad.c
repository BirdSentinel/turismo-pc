/* Adds a flat quad spanning corner rect[0] to corner rect[1], both inclusive, to ot. */
struct PolyF4 {
    unsigned int tag;
    unsigned int rgb0;
    short x0, y0;
    short x1, y1;
    short x2, y2;
    short x3, y3;
};

extern struct PolyF4 *g_boot_prim_buf_cur;

void *add_fill_quad(unsigned int *ot, unsigned int *rect, unsigned int color)
{
    unsigned int r0 = rect[0];
    unsigned int r1 = rect[1];
    int y0 = (int)r0 >> 16;
    int x0 = (short)r0;
    int y1 = (int)r1 >> 16;
    int x1 = (short)r1;
    int cy = y1 < y0;
    int cx;
    struct PolyF4 *p;
    register unsigned int ot_next __asm__("$5");

    y0 += cy;
    y1 += cy ^ 1;
    p = g_boot_prim_buf_cur;
    p->tag = 0x05000000;
    color ^= 0x29000000;
    __asm__ volatile("" : "=r"(x1) : "0"(x1));
    cx = x1 < x0;
    x0 += cx;
    x1 += cx ^ 1;
    p->rgb0 = color;
    p->x0 = x0;
    p->y0 = y0;
    p->x1 = x1;
    p->y1 = y0;
    p->x2 = x0;
    p->y2 = y1;
    p->x3 = x1;
    p->y3 = y1;
    __asm__ volatile (
        "lwl %0, 2(%1)\n\t"
        "swl %2, 2(%1)\n\t"
        "swl %0, 2(%3)"
        : "=&r"(ot_next)
        : "r"(ot), "r"((unsigned int)p << 8), "r"(p)
        : "memory");
    g_boot_prim_buf_cur = p + 1;
    return p;
}
