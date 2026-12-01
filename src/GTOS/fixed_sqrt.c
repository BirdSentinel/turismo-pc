int fixed_sqrt(unsigned int value, int fraction)
{
    int digits, leading;
    int scratch[2];
    int root, twice, rem, trial, pair;

    if (value == 0)
        return 0;
    digits = 16;
    if ((int)value >= 0) {
        __asm__ volatile (
            "mtc2 %1, $30\n\t"
            "nop\n\t"
            "nop\n\t"
            "mfc2 %0, $31"
            : "=r"(leading) : "r"(value));
        digits = (((31 - leading) & ~1) + 2) >> 1;
    }
    root = 0;
    twice = 0;
    rem = 0;
    value <<= 32 - digits - digits;
    do {
        --digits;
        root <<= 1;
        pair = value >> 30;
        value <<= 2;
        rem <<= 2;
        rem |= pair;
        twice <<= 1;
        trial = twice + 1;
        rem -= trial;
        if (rem < 0) {
            rem += trial;
        } else {
            root++;
            twice = trial + 1;
        }
    } while (digits);
    digits = fraction;
    while (digits != 0) {
        --digits;
        rem <<= 2;
        twice <<= 1;
        trial = twice + 1;
        rem -= trial;
        root <<= 1;
        if (rem < 0) {
            rem += trial;
        } else {
            root++;
            twice = trial + 1;
        }
    }
    return root;
}
