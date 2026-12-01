int bcd_to_int(unsigned int bcd)
{
    int sh = 32;
    int res = 0;

    do {
        unsigned int d;
        sh -= 4;
        d = (bcd >> sh) & 0xf;
        res = res * 10 + d;
    } while (sh != 0);
    return res;
}
