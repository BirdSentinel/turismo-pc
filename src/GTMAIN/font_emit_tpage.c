extern unsigned int *g_gtmain_prim_alloc_ptr;

void *font_emit_tpage(unsigned short *font, void *ot)
{
    unsigned int gpu_stat = *(volatile unsigned int *)0x1f801814;
    unsigned int cmd = (font[5] | (gpu_stat & 0x600)) | 0xe1000000;
    unsigned int *p = g_gtmain_prim_alloc_ptr;
    p[0] = 0x01000000;
    p[1] = cmd;
    __asm__ volatile(
        "lwl %0, 2(%1)\n\t"
        "swl %2, 2(%1)\n\t"
        "swl %0, 2(%3)"
        : "=&r"(cmd) : "r"(ot), "r"((unsigned int)p << 8), "r"(p) : "memory");
    g_gtmain_prim_alloc_ptr = p + 2;
    return p;
}
