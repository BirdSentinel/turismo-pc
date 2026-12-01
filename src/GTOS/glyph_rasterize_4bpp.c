extern unsigned short k_kanji_nibble_aa_lut[16];

void glyph_rasterize_4bpp(unsigned char *dst, const unsigned short *src, int stride)
{
    unsigned int prevRight, prevLeft;
    int phase, rows;
    const unsigned short *row;

    if (stride < 0)
        stride = -stride;
    stride *= 4;
    row = src;
    prevRight = 0;
    prevLeft = 0;
    phase = 2;
    rows = 15;
    do {
        unsigned int bits = *row++;
        int weight = 4 - phase;
        unsigned int left, right, a, b;

        if (rows == 0)
            bits = 0;
        a = k_kanji_nibble_aa_lut[bits & 15];
        b = k_kanji_nibble_aa_lut[(bits >> 4) & 15];
        left = (a << 15) | b;
        a = k_kanji_nibble_aa_lut[(bits >> 8) & 15];
        b = k_kanji_nibble_aa_lut[bits >> 12];
        right = (a << 15) | b;
        if (phase != 0) {
            unsigned int lo, hi;
            int n = phase;
            b = 0;
            a = prevLeft;
            if (--n != 0) {
                a += prevLeft;
                b += prevRight;
                --n;
            }
            b += prevRight;
            if (n != 0) {
                a += prevLeft;
                b += prevRight;
            }
            n = weight - 1;
            a += left;
            if (n != 0) {
                a += left;
                b += right;
                n = weight - 2;
            }
            b += right;
            if (n != 0) {
                a += left;
                b += right;
            }
            lo = a & 31;
            if (lo == 16)
                lo = 15;
            hi = (a >> 1) & 0x1f0;
            if (hi == 0x100)
                hi = 0xf0;
            dst[0] = lo | hi;
            lo = (a >> 10) & 31;
            if (lo == 16)
                lo = 15;
            hi = (a >> 11) & 0x1f0;
            if (hi == 0x100)
                hi = 0xf0;
            dst[1] = lo | hi;
            lo = (a >> 20) & 31;
            if (lo == 16)
                lo = 15;
            hi = (a >> 21) & 0x1f0;
            if (hi == 0x100)
                hi = 0xf0;
            dst[2] = lo | hi;
            lo = b & 31;
            if (lo == 16)
                lo = 15;
            hi = (b >> 1) & 0x1f0;
            if (hi == 0x100)
                hi = 0xf0;
            dst[3] = lo | hi;
            lo = (b >> 10) & 31;
            if (lo == 16)
                lo = 15;
            hi = (b >> 11) & 0x1f0;
            if (hi == 0x100)
                hi = 0xf0;
            dst[4] = lo | hi;
            lo = (b >> 20) & 31;
            if (lo == 16)
                lo = 15;
            hi = (b >> 21) & 0x1f0;
            if (hi == 0x100)
                hi = 0xf0;
            dst[5] = lo | hi;
            dst += stride;
        }
        phase = (phase - 1) & 3;
        prevLeft = left;
        prevRight = right;
    } while (--rows >= 0);
}
