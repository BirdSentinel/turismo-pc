extern unsigned int *g_gtmain_prim_alloc_ptr;

void *add_tpage_prim(unsigned int *ot, unsigned short tpage)
{
    unsigned int *p = g_gtmain_prim_alloc_ptr;
    register unsigned int ot_next __asm__("$5");

    p[0] = 0x01000000;
    p[1] = 0xe1000000 | tpage;
    __asm__ volatile (
        "lwl %0, 2(%1)\n\t"
        "swl %2, 2(%1)\n\t"
        "swl %0, 2(%3)"
        : "=&r"(ot_next)
        : "r"(ot), "r"((unsigned int)p << 8), "r"(p)
        : "memory");
    g_gtmain_prim_alloc_ptr = p + 2;
    return p;
}
asm("\t.globl\tadd_draw_mode\nadd_draw_mode = add_tpage_prim\n");
