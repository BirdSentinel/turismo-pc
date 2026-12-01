/* Matrix library: shifts each element of a 3x3 matrix right by shift, or left when shift is negative.
   matrix_shift_left(dst, src, shift) negates shift and falls through into matrix_shift_right. */
__asm__(
    ".text\n"
    ".globl matrix_shift_left\n"
    ".ent matrix_shift_left\n"
    "matrix_shift_left:\n"
    "\tsub $6, $0, $6\n"
    ".end matrix_shift_left\n"
);

void matrix_shift_right(short *dst, short *src, int shift)
{
    if (shift != 0 || src != dst) {
        int m0 = src[0];
        int m1 = src[1];
        int m2 = src[2];
        int m3 = src[3];
        int m4 = src[4];
        int m5 = src[5];
        int m6 = src[6];
        int m7 = src[7];
        int m8 = src[8];
        if (shift >= 0) {
            m0 >>= shift;
            m1 >>= shift;
            m2 >>= shift;
            m3 >>= shift;
            m4 >>= shift;
            m5 >>= shift;
            m6 >>= shift;
            m7 >>= shift;
            m8 >>= shift;
        } else {
            shift = -shift;
            m0 <<= shift;
            m1 <<= shift;
            m2 <<= shift;
            m3 <<= shift;
            m4 <<= shift;
            m5 <<= shift;
            m6 <<= shift;
            m7 <<= shift;
            m8 <<= shift;
        }
        dst[0] = m0;
        dst[1] = m1;
        dst[2] = m2;
        dst[3] = m3;
        dst[4] = m4;
        dst[5] = m5;
        dst[6] = m6;
        dst[7] = m7;
        dst[8] = m8;
    }
}
