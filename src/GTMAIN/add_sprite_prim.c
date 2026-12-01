struct Sprt {
    unsigned int tag;
    unsigned int rgb0;
    unsigned int xy0;
    unsigned int uv0;
    unsigned int wh;
};

extern struct Sprt *g_gtmain_prim_alloc_ptr;

void *add_sprite_prim(unsigned int *ot, unsigned int xy0, unsigned int uv0, unsigned int wh, unsigned int rgb0)
{
    struct Sprt *p = g_gtmain_prim_alloc_ptr;
    register unsigned int ot_next __asm__("$5");

    p->tag = 0x04000000;
    p->rgb0 = rgb0 ^ 0x65000000;
    p->xy0 = xy0;
    p->uv0 = uv0;
    p->wh = wh;
    __asm__ volatile (
        "lwl %0, 2(%1)\n\t"
        "swl %2, 2(%1)\n\t"
        "swl %0, 2(%3)"
        : "=&r"(ot_next)
        : "r"(ot), "r"((unsigned int)p << 8), "r"(p)
        : "memory");
    g_gtmain_prim_alloc_ptr = p + 1;
    return p;
}
asm("\t.globl\tadd_sprt\nadd_sprt = add_sprite_prim\n");
