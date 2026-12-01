extern unsigned int *g_gtmain_prim_alloc_ptr;

void *draw_line_f2(unsigned int *ot, unsigned int *a1, unsigned int a2)
{
    unsigned int w0 = a1[0];
    unsigned int w1 = a1[1];
    unsigned int *p = g_gtmain_prim_alloc_ptr;
    register unsigned int prev_link __asm__("$5");

    p[0] = 0x03000000;
    p[1] = a2 ^ 0x41000000;
    p[2] = w0;
    p[3] = w1;
    __asm__ volatile (
        "lwl %0, 2(%1)\n\t"
        "swl %2, 2(%1)\n\t"
        "swl %0, 2(%3)"
        : "=&r"(prev_link)
        : "r"(ot), "r"((unsigned int)p << 8), "r"(p)
        : "memory");
    g_gtmain_prim_alloc_ptr = p + 4;
    return p;
}
