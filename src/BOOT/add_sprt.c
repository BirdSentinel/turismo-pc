/* Adds a textured sprite from the primitive buffer to an ordering table entry. */

struct Sprt {
    unsigned int tag;
    unsigned int rgb0;          /* colour; high byte the GPU code */
    unsigned int xy0;
    unsigned int uv0;
    unsigned int wh;
};

extern struct Sprt *g_boot_prim_buf_cur;

void *add_sprt(unsigned int *ot, unsigned int xy0, unsigned int uv0, unsigned int wh, unsigned int rgb0)
{
    struct Sprt *p = g_boot_prim_buf_cur;
    register unsigned int ot_next __asm__("$5");

    p->tag = 0x04000000;
    p->rgb0 = rgb0 ^ 0x65000000;   /* 0x65: free-size sprite, raw texture */
    p->xy0 = xy0;
    p->uv0 = uv0;
    p->wh = wh;
    /* Links p into the OT entry through the low 24 bits of both tags, keeping
       their length bytes. */
    __asm__ volatile (
        "lwl %0, 2(%1)\n\t"
        "swl %2, 2(%1)\n\t"
        "swl %0, 2(%3)"
        : "=&r"(ot_next)
        : "r"(ot), "r"((unsigned int)p << 8), "r"(p)
        : "memory");
    g_boot_prim_buf_cur = p + 1;
    return p;
}
