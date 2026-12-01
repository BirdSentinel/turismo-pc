void *crt_memcpy(void *dst, const void *src, unsigned int n)
{
    unsigned char *d;
    const unsigned char *s;

    if (src != dst) {
        d = (unsigned char *)dst;
        s = (const unsigned char *)src;
        while (n-- != 0) {
            *d++ = *s++;
        }
    }
    return dst;
}

asm("\t.globl\tmemcpy\nmemcpy = crt_memcpy\n");
