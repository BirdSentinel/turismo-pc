extern unsigned int *g_gtmenu_pkt_ptr;

void *emit_draw_area_prim(unsigned int *ot, unsigned int a1, unsigned int a2, unsigned int a3)
{
    unsigned int *p = g_gtmenu_pkt_ptr;
    register unsigned int ot_next __asm__("$5");

    p[0] = 0x03000000;
    p[1] = a2 | 0xe3000000;
    p[2] = a3 | 0xe4000000;
    p[3] = a1 | 0xe5000000;
    __asm__ volatile (
        "lwl %0, 2(%1)\n\t"
        "swl %2, 2(%1)\n\t"
        "swl %0, 2(%3)"
        : "=&r"(ot_next)
        : "r"(ot), "r"((unsigned int)p << 8), "r"(p)
        : "memory");
    g_gtmenu_pkt_ptr = p + 4;
    return p;
}
