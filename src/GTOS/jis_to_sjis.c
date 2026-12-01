unsigned short jis_to_sjis_gtos(unsigned short a0)
{
    unsigned int hi, lo, r;
    if (a0 == 11647) {
        return 0x877f;
    }
    hi = a0 >> 8;
    lo = a0 & 0xff;
    r = ((hi + 33) << 7) ^ 0xa000;
    if ((hi & 1) == 0) {
        r -= 2;
    } else {
        r -= (lo < 96);
        r += 32;
    }
    return r + lo;
}
