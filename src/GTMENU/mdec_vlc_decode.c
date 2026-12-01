extern unsigned int k_gtmenu_huff_decode_table[];

void mdec_vlc_decode(unsigned short *src, unsigned short *dst)
{
    unsigned short *out;
    unsigned short *in;
    int left;
    unsigned int bits;
    unsigned int q;
    unsigned short *end;
    int code;
    unsigned int e;
    int v;
    int n;
    int t;

    out = dst + 2;
    in = src + 6;
    left = 16;
    dst[0] = src[0];
    dst[1] = src[1];
    bits = src[4];
    q = src[2] << 10;
    end = out + src[0] * 2;
    bits <<= 16;
    bits |= src[5];
    for (;;) {
        unsigned int dc = bits >> 22;
        if (dc == 511)
            break;
        *out++ = q | dc;
        n = 10;
        for (;;) {
            left -= n;
            bits <<= n;
            if (left <= 0) {
                left += 16;
                bits |= *in++ << (16 - left);
            }
            __asm__ volatile ("mtc2 %0, $30" : : "r"(bits));
            if ((int)bits < 0) {
                code = bits >> 29;
                if (code < 6) {
                    n = 2;
                    break;
                }
                n = 3;
                v = 1023;
                if (code == 6)
                    v = 1;
                *out++ = v;
            } else {
                __asm__ ("mfc2 %0, $31" : "=r"(n));
                t = n << 8;
                if ((bits >> 23) == 0) {
                    left -= 9;
                    bits <<= 9;
                    if (left <= 0) {
                        left += 16;
                        bits |= *in++ << (16 - left);
                    }
                    n -= 9;
                } else if (n == 5) {
                    left -= 6;
                    bits <<= 6;
                    if (left <= 0) {
                        left += 16;
                        bits |= *in++ << (16 - left);
                    }
                    *out++ = bits >> 16;
                    n = 16;
                    continue;
                }
                t += (bits >> (23 - n)) & 0xfc;
                e = *(unsigned int *)(((char *)k_gtmenu_huff_decode_table - 0x100) + t);
                out++;
                n = e >> 26;
                out[-1] = e;
            }
        }
        *out++ = 0xfe00;
        left -= n;
        bits <<= n;
        if (left <= 0) {
            left += 16;
            bits |= *in++ << (16 - left);
        }
    }
    while (out < end)
        *out++ = 0xfe00;
}
