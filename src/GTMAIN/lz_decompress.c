void *lz_decompress(unsigned char *out_buf, unsigned char *src, int rem)
{
    unsigned char *dst = out_buf;
    int flags = 0;
    int bit = 0;
    while (rem > 0) {
        unsigned int w;
        if (bit == 0) {
            flags = *src++;
        } else {
            flags >>= 1;
        }
        __asm__ volatile("lwr %0, 0(%1)" : "=r"(w) : "r"(src));
        src++;
        if (!(flags & 1)) {
            *dst++ = w;
            rem--;
        } else {
            int len;
            int dist;
            int hi;
            __asm__ volatile("lwl %0, 2(%2)" : "=r"(w) : "0"(w), "r"(src));
            src++;
            len = w & 0xff;
            dist = w >> 8;
            hi = dist & 0x80;
            dist &= 0x7f;
            if (hi != 0) {
                dist = (dist << 8) | ((w >> 16) & 0xff);
                src++;
            }
            len += 3;
            rem -= len;
            dist++;
            if (rem < 0) {
                len += rem;
            }
            {
                unsigned char *copy = dst - dist;
                if (dist >= 4) {
                    while (len >= 4) {
                        __asm__ volatile("lwr %0, 0(%1)" : "=r"(w) : "r"(copy));
                        __asm__ volatile("lwl %0, 3(%2)" : "=r"(w) : "0"(w), "r"(copy));
                        len -= 4;
                        __asm__ volatile("swr %0, 0(%1)\n\tswl %0, 3(%1)" : : "r"(w), "r"(dst) : "memory");
                        copy += 4;
                        dst += 4;
                    }
                }
                while (len != 0) {
                    len--;
                    *dst++ = *copy++;
                }
            }
        }
        bit = (bit + 1) & 7;
    }
    return out_buf;
}
asm("\t.globl\tlz77_decompress\nlz77_decompress = lz_decompress\n");
