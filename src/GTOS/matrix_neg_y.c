/* Copies a packed MATRIX with its second row (m10, m11, m12) negated; dst may be src. */
void matrix_neg_y(unsigned int *dst, unsigned int *src)
{
    unsigned int mask = 0xffff0000;
    unsigned int one = 0x10000;
    unsigned int w1, w2;
    if (src != dst) {
        unsigned int t0, t1, t2;
        t0 = src[0];
        t1 = src[3];
        dst[0] = t0;
        t2 = src[4];
        dst[3] = t1;
        dst[4] = t2;
    }
    w2 = -src[2];
    w1 = src[1];
    if ((w2 & 0xffff) != 0) {
        w2 += one;
    }
    dst[2] = w2;
    dst[1] = (w1 ^ mask) + one;
}
