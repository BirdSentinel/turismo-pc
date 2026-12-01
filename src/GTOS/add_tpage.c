/* Draw-mode packet (GP0 0xE1) linked into an ordering table entry: the font's
   texture page, keeping GPUSTAT bits 9-10 (dither, draw to display area). */
extern unsigned int *g_gtos_gpu_pkt_ptr;

void *add_tpage(unsigned short *font, void *ot)
{
    unsigned int gpu_stat = *(volatile unsigned int *)0x1f801814;
    unsigned int cmd = (font[5] | (gpu_stat & 0x600)) | 0xe1000000;
    unsigned int *p = g_gtos_gpu_pkt_ptr;
    p[0] = 0x01000000;
    p[1] = cmd;
    __asm__ volatile(
        "lwl %0, 2(%1)\n\t"
        "swl %2, 2(%1)\n\t"
        "swl %0, 2(%3)"
        : "=&r"(cmd) : "r"(ot), "r"((unsigned int)p << 8), "r"(p) : "memory");
    g_gtos_gpu_pkt_ptr = p + 2;
    return p;
}
