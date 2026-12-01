void *crt_memmove(void *dst, const void *src, unsigned int n)
{
    int ofs;
    int step;
    unsigned char *d;
    const unsigned char *s;

    if (src != dst) {
        ofs = 0;
        step = 1;
        if (src < dst) {
            ofs = n - 1;
            step = -1;
        }
        s = (const unsigned char *)src + ofs;
        d = (unsigned char *)dst + ofs;
        while (n-- != 0) {
            *d = *s;
            s += step;
            d += step;
        }
    }
    return dst;
}
