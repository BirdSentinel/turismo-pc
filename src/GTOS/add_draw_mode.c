/* Draw-mode packet (GP0 0xE1) linked into an ordering table entry. */
extern unsigned int *g_gtos_gpu_pkt_ptr;

void *add_draw_mode(unsigned int *ot, unsigned short mode)
{
    unsigned int *p = g_gtos_gpu_pkt_ptr;
    register unsigned int link __asm__("$5");  /* kept: the plain form compiles differently; cause not established */

    p[0] = 0x01000000;
    p[1] = 0xe1000000 | mode;
    __asm__ volatile (
        "lwl %0, 2(%1)\n\t"
        "swl %2, 2(%1)\n\t"
        "swl %0, 2(%3)"
        : "=&r"(link)
        : "r"(ot), "r"((unsigned int)p << 8), "r"(p)
        : "memory");
    g_gtos_gpu_pkt_ptr = p + 2;
    return p;
}
