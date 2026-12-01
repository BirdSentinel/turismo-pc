extern unsigned int *g_gtmenu_pkt_ptr;

void *emit_tpage_prim(unsigned int *ot, unsigned short tpage)
{
    unsigned int *p = g_gtmenu_pkt_ptr;
    register unsigned int prev_link __asm__("$5");

    p[0] = 0x01000000;
    p[1] = 0xe1000000 | tpage;
    __asm__ volatile (
        "lwl %0, 2(%1)\n\t"
        "swl %2, 2(%1)\n\t"
        "swl %0, 2(%3)"
        : "=&r"(prev_link)
        : "r"(ot), "r"((unsigned int)p << 8), "r"(p)
        : "memory");
    g_gtmenu_pkt_ptr = p + 2;
    return p;
}
