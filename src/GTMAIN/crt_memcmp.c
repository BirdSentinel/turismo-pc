int crt_memcmp(const void *a, const void *b, unsigned int n)
{
    const unsigned char *p1 = (const unsigned char *)a;
    const unsigned char *p2 = (const unsigned char *)b;

    while (n != 0) {
        unsigned char c1 = *p1++;
        unsigned int c2 = *p2++;
        if (c1 < c2) {
            return -1;
        }
        if (c1 > c2) {
            return 1;
        }
        n--;
    }
    return 0;
}
