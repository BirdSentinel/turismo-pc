int atan2_short(int, int);

int atan2_long(int x, int y)
{
    int s;

    s = y ^ (y >> 31);
    s |= x ^ (x >> 31);

    __asm__ volatile (
        ".set noreorder\n\t"
        "mtc2 %1, $30\n\t"
        "nop\n\t"
        "nop\n\t"
        "mfc2 %0, $31\n\t"
        ".set reorder"
        : "=r"(s)
        : "r"(s)
    );
    s = 18 - s;
    if (s > 0) {
        y >>= s;
        x >>= s;
    }
    return (short)atan2_short((short)x, (short)y);
}
