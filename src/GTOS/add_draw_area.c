/* Draw-area and drawing-offset packets (GP0 0xE3, 0xE4, 0xE5) linked into an
   ordering table entry; each argument comes packed as the GPU takes it. */
extern unsigned int *g_gtos_gpu_pkt_ptr;

void *add_draw_area(unsigned int *ot, unsigned int offset, unsigned int top_left, unsigned int bottom_right)
{
    unsigned int *p = g_gtos_gpu_pkt_ptr;
    register unsigned int prev_link __asm__("$5");

    p[0] = 0x03000000;
    p[1] = top_left | 0xe3000000;
    p[2] = bottom_right | 0xe4000000;
    p[3] = offset | 0xe5000000;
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
