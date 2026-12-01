int blend_color16(unsigned short c0, unsigned short c1, short t)
{
    int w;
    int r0, g0, b0, s0;
    int r1, g1, b1, s1;
    unsigned int r, g, b;
    int s;

    w = 4096 - t;
    r0 = c0 & 0x1f;
    g0 = (c0 >> 5) & 0x1f;
    b0 = (c0 >> 10) & 0x1f;
    s0 = c0 >> 15;
    __asm__ volatile (
        ".set noreorder\n\t"
        "mtc2 %0, $8\n\t"
        "mtc2 %1, $9\n\t"
        "mtc2 %2, $10\n\t"
        "mtc2 %3, $11\n\t"
        "nop\n\t"
        "nop\n\t"
        ".word 0x4b90003d\n\t"
        ".set reorder"
        : : "r"(w), "r"(r0), "r"(g0), "r"(b0)
    );
    w = t;
    r1 = c1 & 0x1f;
    g1 = (c1 >> 5) & 0x1f;
    b1 = (c1 >> 10) & 0x1f;
    s1 = c1 >> 15;
    __asm__ volatile (
        ".set noreorder\n\t"
        "mtc2 %0, $8\n\t"
        "mtc2 %1, $9\n\t"
        "mtc2 %2, $10\n\t"
        "mtc2 %3, $11\n\t"
        "nop\n\t"
        "nop\n\t"
        ".word 0x4ba0003e\n\t"
        ".set reorder"
        : : "r"(w), "r"(r1), "r"(g1), "r"(b1)
    );
    s = s0;
    if (t >= 2048) s = s1;
    __asm__ volatile (
        ".set noreorder\n\t"
        "mfc2 %0, $25\n\t"
        "mfc2 %1, $26\n\t"
        "mfc2 %2, $27\n\t"
        ".set reorder"
        : "=r"(r), "=r"(g), "=r"(b)
    );
    r >>= 12;
    g >>= 12;
    b >>= 12;
    return (r | (g << 5) | (b << 10) | (s << 15)) & 0xffff;
}
