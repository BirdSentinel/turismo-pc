static void gtmain_matrix_neg_y(unsigned int *a0, unsigned int *a1)
{
    unsigned int mask = 0xffff0000;
    unsigned int one = 0x10000;
    unsigned int w1, w2;
    if (a1 != a0) {
        unsigned int t0, t1, t2;
        t0 = a1[0];
        t1 = a1[3];
        a0[0] = t0;
        t2 = a1[4];
        a0[3] = t1;
        a0[4] = t2;
    }
    w2 = -a1[2];
    w1 = a1[1];
    if ((w2 & 0xffff) != 0) {
        w2 += one;
    }
    a0[2] = w2;
    a0[1] = (w1 ^ mask) + one;
}
asm("\t.globl\tmatrix_neg_y\nmatrix_neg_y = gtmain_matrix_neg_y\n");
