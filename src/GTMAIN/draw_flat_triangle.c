extern unsigned int *g_gtmain_prim_alloc_ptr;

void draw_flat_triangle(char *a0, unsigned int *a1, unsigned int a2)
{
    unsigned int **pp = &g_gtmain_prim_alloc_ptr;
    unsigned int *p = *pp;
    register unsigned int prev_tag __asm__("$2");
    register unsigned int p8 __asm__("$5") = (unsigned int)p << 8;
    p[0] = 0x04000000;
    p[1] = (a2 & 0x00ffffff) | 0x20000000;
    p[2] = a1[0];
    p[3] = a1[1];
    p[4] = a1[2];
    __asm__ volatile (
        "lwl %0, 0(%1)\n\t"
        "swl %2, 2(%3)\n\t"
        "swl %0, 2(%4)"
        : "=r"(prev_tag)
        : "r"(a0 + 2), "r"(p8), "r"(a0), "r"(p)
        : "memory"
    );
    *pp = p + 5;
}
