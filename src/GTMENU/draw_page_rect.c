struct PageFillRect {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
};
extern unsigned int *g_gtmenu_pkt_ptr;

void draw_page_rect(unsigned int *ot, unsigned int color, struct PageFillRect r)
{
    unsigned int *p = g_gtmenu_pkt_ptr;
    register unsigned int ot_next __asm__("$6");

    g_gtmenu_pkt_ptr = p + 4;
    __asm__ volatile (
        "lwl %0, 2(%1)\n\t"
        "swl %2, 2(%1)\n\t"
        "swl %0, 2(%3)"
        : "=&r"(ot_next)
        : "r"(ot), "r"((unsigned int)p << 8), "r"(p)
        : "memory");
    ((unsigned char *)p)[3] = 3;
    p[1] = color | 0x60000000;
    ((unsigned short *)p)[4] = r.x;
    ((unsigned short *)p)[5] = r.y;
    ((unsigned short *)p)[6] = r.w;
    ((unsigned short *)p)[7] = r.h;
}
