typedef struct {
    unsigned char tag_link_reserved[3];
    unsigned char len;
    unsigned int code;
    short x0;
    short y0;
    short x1;
    short y1;
} LinkUnderlinePrim;

typedef struct {
    unsigned short x, y, w, h;
} LinkUnderlineRect;

extern LinkUnderlinePrim *g_gtmenu_pkt_ptr;
extern unsigned int g_gtmenu_page_cur_text_color;

void draw_link_underline(void *a0, LinkUnderlineRect r)
{
    LinkUnderlinePrim *p1;
    LinkUnderlinePrim *p2;
    unsigned int col;
    register unsigned int line_tag __asm__("$3");
    LinkUnderlinePrim *pkt_next;

    p1 = g_gtmenu_pkt_ptr;
    col = g_gtmenu_page_cur_text_color;
    pkt_next = p1 + 1;
    __asm__("" : "=r"(pkt_next) : "0"(pkt_next));
    line_tag = (unsigned int)p1 << 8;
    __asm__("" : "=r"(line_tag) : "0"(line_tag));
    g_gtmenu_pkt_ptr = pkt_next;
    {
        register unsigned int ot_next __asm__("$2");
        __asm__ volatile (
            "lwl %0, 2(%1)\n\t"
            "swl %2, 2(%1)\n\t"
            "swl %0, 2(%3)"
            : "=&r"(ot_next)
            : "r"(a0), "r"(line_tag), "r"(p1)
            : "memory"
        );
    }
    p1->len = 3;
    p1->code = col | 0x40000000U;
    p1->x0 = r.x + 1;
    p1->y0 = r.y + r.h - 2;
    p1->x1 = r.x + r.w - 2;
    p1->y1 = r.y + r.h - 2;

    p2 = g_gtmenu_pkt_ptr;
    g_gtmenu_pkt_ptr = p2 + 1;
    {
        register unsigned int ot_next __asm__("$3");
        __asm__ volatile (
            "lwl %0, 2(%1)\n\t"
            "swl %2, 2(%1)\n\t"
            "swl %0, 2(%3)"
            : "=&r"(ot_next)
            : "r"(a0), "r"((unsigned int)p2 << 8), "r"(p2)
            : "memory"
        );
    }
    p2->len = 3;
    p2->code = col | 0x62000000U;
    p2->x0 = r.x;
    p2->y0 = r.y + r.h - 3;
    p2->x1 = r.w;
    p2->y1 = 3;
}
