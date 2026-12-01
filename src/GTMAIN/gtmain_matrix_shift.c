/* Alternate entry: negate the shift count, then fall through. */
__asm__(
    ".text\n"
    ".globl gtmain_matrix_shift_left\n"
    ".ent gtmain_matrix_shift_left\n"
    "gtmain_matrix_shift_left:\n"
    "\tsub $6, $0, $6\n"
    ".end gtmain_matrix_shift_left\n"
);

void gtmain_matrix_shift_right(short *a0, short *a1, int a2)
{
    if (a2 != 0 || a1 != a0) {
        int m0 = a1[0];
        int m1 = a1[1];
        int m2 = a1[2];
        int m3 = a1[3];
        int m4 = a1[4];
        int m5 = a1[5];
        int m6 = a1[6];
        int m7 = a1[7];
        int m8 = a1[8];
        if (a2 >= 0) {
            m0 >>= a2;
            m1 >>= a2;
            m2 >>= a2;
            m3 >>= a2;
            m4 >>= a2;
            m5 >>= a2;
            m6 >>= a2;
            m7 >>= a2;
            m8 >>= a2;
        } else {
            a2 = -a2;
            m0 <<= a2;
            m1 <<= a2;
            m2 <<= a2;
            m3 <<= a2;
            m4 <<= a2;
            m5 <<= a2;
            m6 <<= a2;
            m7 <<= a2;
            m8 <<= a2;
        }
        a0[0] = m0;
        a0[1] = m1;
        a0[2] = m2;
        a0[3] = m3;
        a0[4] = m4;
        a0[5] = m5;
        a0[6] = m6;
        a0[7] = m7;
        a0[8] = m8;
    }
}
asm("\t.globl\tmatrix_shift_right\nmatrix_shift_right = gtmain_matrix_shift_right\n");
