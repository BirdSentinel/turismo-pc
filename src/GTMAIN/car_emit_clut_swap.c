struct CopyPkt {
    unsigned char pad[3];
    unsigned char len;
    unsigned int save_cmd;
    unsigned int save_src;
    unsigned int save_dst;
    unsigned int wh0;
    unsigned int move_cmd;
    unsigned int move_src;
    unsigned int move_dst;
    unsigned int wh1;
    unsigned int restore_cmd;
    unsigned int restore_src;
    unsigned int restore_dst;
    unsigned int wh2;
};
extern struct CopyPkt *g_gtmain_prim_alloc_ptr;

void car_emit_clut_swap(unsigned int *a0, unsigned int a1, unsigned int a2)
{
    unsigned int idx = a1 + 194;
    unsigned int x = (idx & 0x3f) << 4;
    unsigned int xy0 = x & 0xffff;
    unsigned int y = (idx >> 6) << 16;
    unsigned int xy1;
    unsigned int wh;
    struct CopyPkt *p;
    xy0 |= y;
    xy1 = (x + 16) | y;
    wh = 0x00010010;
    p = g_gtmain_prim_alloc_ptr;
    p->move_src = xy1;
    p->restore_dst = xy1;
    p->save_cmd = 0x80000000;
    p->move_cmd = 0x80000000;
    p->restore_cmd = 0x80000000;
    p->len = 12;
    p->save_src = xy0;
    p->save_dst = a2;
    p->move_dst = xy0;
    p->restore_src = a2;
    p->wh0 = wh;
    p->wh1 = wh;
    p->wh2 = wh;
    {
        register unsigned int ot_next __asm__("$5");
        __asm__ volatile (
            "lwl %0, 2(%1)\n\t"
            "swl %2, 2(%1)\n\t"
            "swl %0, 2(%3)"
            : "=&r"(ot_next)
            : "r"(a0), "r"((unsigned int)(p) << 8), "r"(p)
            : "memory");
    }
    g_gtmain_prim_alloc_ptr = p + 1;
}
