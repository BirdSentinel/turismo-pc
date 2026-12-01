/* Adds a draw-mode packet selecting a font's texture page to an ordering table. */
#include "menu_font.h"

extern unsigned int *g_gtmenu_pkt_ptr;

void font_add_tpage(MenuFont *font, unsigned int *ot)
{
    unsigned int stat = *(volatile unsigned int *)0x1f801814;
    unsigned int cmd = font->tpage | (stat & 0x200) | 0xe1000000;
    unsigned int *p = g_gtmenu_pkt_ptr;
    register unsigned int prev_link __asm__("$4");

    g_gtmenu_pkt_ptr = p + 2;
    __asm__ volatile (
        "lwl %0, 2(%1)\n\t"
        "swl %2, 2(%1)\n\t"
        "swl %0, 2(%3)"
        : "=&r"(prev_link)
        : "r"(ot), "r"((unsigned int)p << 8), "r"(p)
        : "memory");
    ((unsigned char *)p)[3] = 1;
    p[1] = cmd;
}
