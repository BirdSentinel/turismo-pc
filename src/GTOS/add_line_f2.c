/* Flat two-vertex line packet linked into an ordering table entry. */
extern unsigned int *g_gtos_gpu_pkt_ptr;

void *add_line_f2(unsigned int *ot, unsigned int *xy, unsigned int color)
{
    unsigned int xy0 = xy[0];
    unsigned int xy1 = xy[1];
    unsigned int *p = g_gtos_gpu_pkt_ptr;
    register unsigned int prev_link __asm__("$5");

    p[0] = 0x03000000;
    p[1] = color ^ 0x41000000;
    p[2] = xy0;
    p[3] = xy1;
    __asm__ volatile (
        "lwl %0, 2(%1)\n\t"
        "swl %2, 2(%1)\n\t"
        "swl %0, 2(%3)"
        : "=&r"(prev_link)
        : "r"(ot), "r"((unsigned int)p << 8), "r"(p)
        : "memory");
    g_gtos_gpu_pkt_ptr = p + 4;
    return p;
}
