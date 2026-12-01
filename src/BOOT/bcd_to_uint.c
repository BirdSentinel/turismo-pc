unsigned int bcd_to_uint(unsigned int bcd)
{
    int shift = 32;
    unsigned int res = 0;

    do {
        unsigned int d;
        shift -= 4;
        d = (bcd >> shift) & 0xf;
        res = res * 10 + d;
    } while (shift != 0);
    return res;
}
