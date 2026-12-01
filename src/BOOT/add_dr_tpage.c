/* Primitives: adds a texture-page change (GPU command 0xE1) to an ordering-table entry. */
extern unsigned int *g_boot_prim_buf_cur;

void *add_dr_tpage(unsigned int *ot, unsigned short tpage)
{
    unsigned int *prim = g_boot_prim_buf_cur;
    register unsigned int prev_tag __asm__("$5");

    prim[0] = 0x01000000;
    prim[1] = 0xe1000000 | tpage;
    __asm__ volatile (
        "lwl %0, 2(%1)\n\t"
        "swl %2, 2(%1)\n\t"
        "swl %0, 2(%3)"
        : "=&r"(prev_tag)
        : "r"(ot), "r"((unsigned int)prim << 8), "r"(prim)
        : "memory");
    g_boot_prim_buf_cur = prim + 2;
    return prim;
}
