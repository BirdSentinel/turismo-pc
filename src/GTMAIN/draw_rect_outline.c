typedef struct {
    unsigned char addr[3];
    unsigned char len;
    unsigned int color;
    short x0, y0;
    short x1, y1;
} LineF2;

extern unsigned int *g_gtmain_prim_alloc_ptr;

int draw_rect_outline(unsigned int *ot, unsigned int *rect, unsigned int color)
{
    register unsigned int *ot_r __asm__("$11") = ot;
    register LineF2 *p __asm__("$5");
    LineF2 *head;
    register LineF2 *last __asm__("$7");
    unsigned int next_link;
    int w0 = ((volatile int *)rect)[0];
    int w1 = ((volatile int *)rect)[1];
    register int y0 __asm__("$4") = w0 >> 16;
    register int s1 __asm__("$5") = w0 << 16;
    register int x0 __asm__("$8") = s1 >> 16;
    register int t __asm__("$5") = x0;
    register int s2 __asm__("$2") = w1 << 16;
    register int x1 __asm__("$9") = s2 >> 16;
    int y1 = w1 >> 16;

    if (x1 < x0) {
        x0 = x1;
        x1 = t;
    }
    if (y1 < y0) {
        int ty = y0;
        y0 = y1;
        y1 = ty;
    }

    last = (LineF2 *)g_gtmain_prim_alloc_ptr;
    color ^= 0x41000000;
    p = last;
    head = last;
    if (x0 == x1 || y0 == y1) {
        *(unsigned int *)p = 0x03000000;
        p->color = color;
        p->x0 = x0;
        p->y0 = y0;
        p->x1 = x1;
        p->y1 = y1;
        p++;
    } else {
        __asm__ volatile (
            "addiu %0, %1, 16\n\tsll %0, %0, 8\n\tswl %0, 2(%1)"
            : "=&r"(next_link), "=r"(p)
            : "1"(p)
            : "memory");
        p->len = 3;
        p->color = color;
        p->x0 = x0;
        p->y0 = y0;
        p->x1 = x1;
        p->y1 = y0;
        p++;
        __asm__ volatile (
            "addiu %0, %1, 16\n\tsll %0, %0, 8\n\tswl %0, 2(%1)"
            : "=&r"(next_link), "=r"(p)
            : "1"(p)
            : "memory");
        last = p;
        p->len = 3;
        p->color = color;
        p->x0 = x0;
        p->y0 = y1;
        p->x1 = x1;
        p->y1 = y1;
        p = last + 1;
        if (y1 - y0 >= 2) {
            __asm__ volatile (
                "addiu %0, %1, 16\n\tsll %0, %0, 8\n\tswl %0, 2(%1)"
                : "=&r"(next_link), "=r"(p)
                : "1"(p)
                : "memory");
            y0++;
            y1--;
            p->len = 3;
            p->color = color;
            p->x0 = x0;
            p->y0 = y0;
            p->x1 = x0;
            p->y1 = y1;
            p++;
            __asm__ volatile (
                "addiu %0, %1, 16\n\tsll %0, %0, 8\n\tswl %0, 2(%1)"
                : "=&r"(next_link), "=r"(p)
                : "1"(p)
                : "memory");
            last = p;
            p->len = 3;
            p->color = color;
            p->x0 = x1;
            p->y0 = y0;
            p->x1 = x1;
            p->y1 = y1;
            p = last + 1;
        }
    }
    {
        unsigned int _sh = (unsigned int)head << 8;
        unsigned int ot_next;
        __asm__ volatile ("lwl %0, 2(%1)" : "=r"(ot_next) : "r"(ot_r));
        __asm__ volatile ("swl %0, 2(%1)" : : "r"(_sh), "r"(ot_r) : "memory");
        __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_next), "r"(last) : "memory");
    }
    g_gtmain_prim_alloc_ptr = (unsigned int *)p;
    return (int)last;
}
asm("\t.globl\tadd_rect_outline\nadd_rect_outline = draw_rect_outline\n");
