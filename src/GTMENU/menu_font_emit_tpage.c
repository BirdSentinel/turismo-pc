extern unsigned short g_gtmenu_ascii_font_tpage;
extern unsigned int *g_gtmenu_pkt_ptr;

unsigned int *menu_font_emit_tpage(unsigned int *ot)
{
    unsigned int stat = *(volatile unsigned int *)0x1f801814;
    unsigned int cmd = g_gtmenu_ascii_font_tpage;
    unsigned int *p;
    register unsigned int prev __asm__("$5");

    cmd |= stat & 0x200;
    cmd |= 0xe1000000U;
    cmd &= ~0x400U;
    p = g_gtmenu_pkt_ptr;
    p[0] = 0x01000000;
    p[1] = cmd;
    __asm__ volatile (
        "lwl %0, 2(%1)\n\t"
        "swl %2, 2(%1)\n\t"
        "swl %0, 2(%3)"
        : "=&r"(prev)
        : "r"(ot), "r"((unsigned int)p << 8), "r"(p)
        : "memory");
    g_gtmenu_pkt_ptr = p + 2;
    return p;
}
