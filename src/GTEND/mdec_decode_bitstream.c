extern unsigned int k_gtend_mdec_vlc_table_base[];
void *lzss_decompress(void *, void *, int);

#define CONSUME(n) do { \
    bits -= (n); \
    buf <<= (n); \
    if (bits <= 0) { \
        bits += 16; \
        buf |= (unsigned int)(*src++) << (c16 - bits); \
    } \
} while (0)

void mdec_decode_bitstream(unsigned short *in_hdr, unsigned short *out)
{
    unsigned short *src;
    int blocks;
    register unsigned char *dc_hi __asm__("$9");
    register unsigned char *dc_lo __asm__("$11");
    unsigned short *dst;
    register unsigned int buf __asm__("$5");
    register int bits __asm__("$4");

    out[0] = in_hdr[0];
    out[1] = in_hdr[1];
    blocks = (((int)in_hdr[2] + 15) >> 4) * (((int)in_hdr[3] + 15) >> 4) * 6;
    {
        unsigned short *dc_src;
        void *abuf;
        unsigned char *dc_ret;
        register unsigned int w0 __asm__("$5");
        register unsigned int w1 __asm__("$3");
        src = in_hdr + 5;
        dc_src = src;
        src = (unsigned short *)((unsigned char *)src + in_hdr[4]);
        abuf = __builtin_alloca(blocks * 2);
        dc_ret = (unsigned char *)lzss_decompress(abuf, dc_src, blocks * 2);
        w0 = src[0];
        w1 = src[1];
        src += 2;
        bits = 16;
        __asm__ volatile("" : "=r"(w0), "=r"(w1), "=r"(bits) : "0"(w0), "1"(w1), "2"(bits));
        dc_hi = dc_ret;
        dc_lo = dc_hi + blocks;
        dst = out + 2;
        __asm__ volatile("" : "=r"(dst) : "0"(dst));
        {
            register int empty_sentinel __asm__("$2");
            blocks--;
            __asm__ volatile("" : "=r"(blocks) : "0"(blocks));
            empty_sentinel = -1;
            __asm__ volatile("" : "=r"(empty_sentinel) : "0"(empty_sentinel));
            buf = (w0 << 16) | w1;
            if (blocks != empty_sentinel) {
                register unsigned int eob_code __asm__("$15") = 0xfe00;
                register int c16 __asm__("$10") = 16;
                register int c6 __asm__("$14") = 6;
                register int c5 __asm__("$13") = 5;
                register int c23 __asm__("$12") = 23;
                __asm__("" : "=r"(eob_code), "=r"(c16), "=r"(c6), "=r"(c5), "=r"(c23) : "0"(eob_code), "1"(c16), "2"(c6), "3"(c5), "4"(c23));
                do {
                    *dst++ = (*dc_hi++ << 8) | *dc_lo++;
                    while (1) {
                        register int lz __asm__("$6");
                        __asm__ volatile ("mtc2 %0, $30" : : "r"(buf));
                        if ((int)buf < 0) {
                            int top = buf >> 29;
                            if (top < 6) {
                                *dst++ = eob_code;
                                CONSUME(2);
                                break;
                            }
                            lz = 3;
                            {
                                unsigned short val = (top == c6) ? 1 : 0x3ff;
                                *dst++ = val;
                            }
                        } else {
                            register int tbl_off __asm__("$8");
                            __asm__ volatile ("mfc2 %0, $31" : "=r"(lz));
                            tbl_off = lz << 8;
                            if ((buf >> 23) == 0) {
                                CONSUME(9);
                                lz -= 9;
                                goto lookup;
                            }
                            if (lz == c5) {
                                CONSUME(6);
                                *dst++ = buf >> 16;
                                lz = 16;
                            } else {
                            lookup:
                                {
                                    register int sh __asm__("$2") = c23 - lz;
                                    unsigned int val;
                                    tbl_off += (buf >> sh) & 0xfc;
                                    val = *(unsigned int *)((char *)k_gtend_mdec_vlc_table_base + tbl_off);
                                    dst++;
                                    lz = val >> 26;
                                    dst[-1] = val;
                                }
                            }
                        }
                        CONSUME(lz);
                    }
                } while (blocks-- != 0);
            }
        }
    }
    {
        unsigned short *end = (unsigned short *)((unsigned char *)(out + 2) + (out[0] << 2));
        while (dst < end) {
            *dst++ = 0xfe00;
        }
    }
}
