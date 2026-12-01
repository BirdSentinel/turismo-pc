/* Links a texture page command for the font's page (halfword 5 of its state) after
   ot, keeping GPUSTAT's dither and draw-to-display bits; returns the packet. */
#include "psx_hw.h"

extern unsigned int *g_gtend_prim_buf_cur;

void *font_emit_tpage(unsigned short *font, void *ot)
{
    unsigned int gpu_stat = *(volatile unsigned int *)GPU_STATUS_ADDR;
    unsigned int cmd = (font[5] | (gpu_stat & 0x600)) | 0xe1000000;
    unsigned int *p = g_gtend_prim_buf_cur;
    p[0] = 0x01000000;
    p[1] = cmd;
    __asm__ volatile(
        "lwl %0, 2(%1)\n\t"
        "swl %2, 2(%1)\n\t"
        "swl %0, 2(%3)"
        : "=&r"(cmd) : "r"(ot), "r"((unsigned int)p << 8), "r"(p) : "memory");
    g_gtend_prim_buf_cur = p + 2;
    return p;
}
