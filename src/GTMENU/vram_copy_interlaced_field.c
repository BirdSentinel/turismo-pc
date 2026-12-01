/* Queues VRAM-to-VRAM copies of one field's lines from x 832 to x 0, 192 wide. */
typedef struct {
    unsigned char ot_link[3];
    unsigned char len;
    unsigned int code;
    short x0;
    short y0;
    short x1;
    short y1;
    short w;
    short h;
} DrMovePrim;

extern DrMovePrim *g_gtmenu_pkt_ptr;

static void vram_copy_interlaced_field(void *ot)
{
    int y;
    int field;
    DrMovePrim *p;

    /* GPUSTAT bit 31: odd line of an interlaced frame */
    field = ((*(volatile unsigned int *)0x1f801814) >> 31) ^ 1;
    for (y = 0; y < 256; y += 2) {
        p = g_gtmenu_pkt_ptr;
        g_gtmenu_pkt_ptr = p + 1;
        {
            register unsigned int prev_link __asm__("$4");
            __asm__ volatile (
                "lwl %0, 2(%1)\n\t"
                "swl %2, 2(%1)\n\t"
                "swl %0, 2(%3)"
                : "=&r"(prev_link)
                : "r"(ot), "r"((unsigned int)p << 8), "r"(p)
                : "memory"
            );
        }
        p->y0 = y + field;
        p->y1 = y + field;
        p->len = 4;
        p->code = 0x80000000U;
        p->x0 = 832;
        p->x1 = 0;
        p->w = 192;
        p->h = 1;
    }
}
