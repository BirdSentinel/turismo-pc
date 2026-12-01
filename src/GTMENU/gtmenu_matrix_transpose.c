/* Transposes a 3x3 rotation matrix; dst may be src. */
void gtmenu_matrix_transpose(short *dst, short *src)
{
    if (src != dst) {
        dst[0] = src[0];
        dst[1] = src[3];
        dst[2] = src[6];
        dst[3] = src[1];
        dst[4] = src[4];
        dst[5] = src[7];
        dst[6] = src[2];
        dst[7] = src[5];
        dst[8] = src[8];
    } else {
        short t1, t2;
        t1 = src[3]; t2 = src[1]; dst[1] = t2; dst[3] = t1;
        t1 = src[6]; t2 = src[2]; dst[2] = t2; dst[6] = t1;
        t1 = src[7]; t2 = src[5]; dst[5] = t2; dst[7] = t1;
    }
}

asm("\t.globl\tmatrix_transpose\nmatrix_transpose = gtmenu_matrix_transpose\n");
