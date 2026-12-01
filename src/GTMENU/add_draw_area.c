/* Adds the GPU drawing-area prims (0xE3 top-left, 0xE4 bottom-right) that clip to a rectangle. */
#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>

typedef struct {
    unsigned char ot_link[3];
    unsigned char len;
    union {
        unsigned int raw;
        struct {
            unsigned int x : 10;
            unsigned int y : 10;
            unsigned int hi : 12;
        } bf;
    } code;
} DrAreaPrim;

extern DrAreaPrim *g_gtmenu_pkt_ptr;

void add_draw_area(void *ot, RECT *rect)
{
    DrAreaPrim *p1;
    DrAreaPrim *p2;

    p1 = g_gtmenu_pkt_ptr;
    g_gtmenu_pkt_ptr = p1 + 1;
    {
        register unsigned int ot_next __asm__("$3");
        __asm__ volatile (
            "lwl %0, 2(%1)\n\t"
            "swl %2, 2(%1)\n\t"
            "swl %0, 2(%3)"
            : "=&r"(ot_next)
            : "r"(ot), "r"((unsigned int)p1 << 8), "r"(p1)
            : "memory"
        );
    }
    p1->len = 1;
    p1->code.raw = 0xe3000000U;
    p1->code.bf.x = rect->x;
    p1->code.bf.y = rect->y;

    p2 = g_gtmenu_pkt_ptr;
    g_gtmenu_pkt_ptr = p2 + 1;
    {
        register unsigned int ot_next __asm__("$3");
        __asm__ volatile (
            "lwl %0, 2(%1)\n\t"
            "swl %2, 2(%1)\n\t"
            "swl %0, 2(%3)"
            : "=&r"(ot_next)
            : "r"(ot), "r"((unsigned int)p2 << 8), "r"(p2)
            : "memory"
        );
    }
    p2->len = 1;
    p2->code.raw = 0xe4000000U;
    p2->code.bf.x = rect->x + rect->w - 1;
    p2->code.bf.y = rect->y + rect->h - 1;
}
