void gtmain_matrix_transpose(short *a0, short *a1)
{
    if (a1 != a0) {
        a0[0] = a1[0];
        a0[1] = a1[3];
        a0[2] = a1[6];
        a0[3] = a1[1];
        a0[4] = a1[4];
        a0[5] = a1[7];
        a0[6] = a1[2];
        a0[7] = a1[5];
        a0[8] = a1[8];
    } else {
        short t1, t2;
        t1 = a1[3]; t2 = a1[1]; a0[1] = t2; a0[3] = t1;
        t1 = a1[6]; t2 = a1[2]; a0[2] = t2; a0[6] = t1;
        t1 = a1[7]; t2 = a1[5]; a0[5] = t2; a0[7] = t1;
    }
}
asm("\t.globl\tmatrix_transpose\nmatrix_transpose = gtmain_matrix_transpose\n");
