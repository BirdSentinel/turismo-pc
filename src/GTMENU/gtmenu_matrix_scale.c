/* Scales a 3x3 rotation matrix on the GTE: dst = src * scale, 4.12; dst may be src. */
void gtmenu_matrix_scale(short *dst, int *src, int scale)
{
    register unsigned int s __asm__("$6");
    register int m __asm__("$5") = (int)src;

    s = scale & 0xffff;
    __asm__ volatile (
        ".set noreorder\n\t"
        "lw $2, 0(%1)\n\t"
        "lw $3, 4(%1)\n\t"
        "ctc2 $2, $0\n\t"
        "lw $2, 8(%1)\n\t"
        "ctc2 $3, $1\n\t"
        "lw $3, 12(%1)\n\t"
        "ctc2 $2, $2\n\t"
        "lw $2, 16(%1)\n\t"
        "ctc2 $3, $3\n\t"
        "ctc2 $2, $4\n\t"
        "mtc2 %0, $0\n\t"
        "move $7, $0\n\t"
        "mtc2 $7, $1\n\t"
        "nop\n\t"
        "nop\n\t"
        ".word 0x4a486012\n\t"
        "mtc2 $7, $4\n\t"
        "mtc2 %0, $5\n\t"
        "sll %0, %0, 16\n\t"
        "mtc2 %0, $2\n\t"
        "mtc2 $7, $3\n\t"
        "mfc2 $2, $9\n\t"
        "mfc2 $3, $10\n\t"
        "mfc2 %1, $11\n\t"
        "nop\n\t"
        "nop\n\t"
        ".word 0x4a48e012\n\t"
        "sh $2, 0(%4)\n\t"
        "sh $3, 6(%4)\n\t"
        "sh %1, 12(%4)\n\t"
        "mfc2 $2, $9\n\t"
        "mfc2 $3, $10\n\t"
        "mfc2 %1, $11\n\t"
        "nop\n\t"
        "nop\n\t"
        ".word 0x4a496012\n\t"
        "sh $2, 2(%4)\n\t"
        "sh $3, 8(%4)\n\t"
        "sh %1, 14(%4)\n\t"
        "mfc2 $2, $9\n\t"
        "mfc2 $3, $10\n\t"
        "mfc2 %1, $11\n\t"
        "sh $2, 4(%4)\n\t"
        "sh $3, 10(%4)\n\t"
        ".set reorder"
        : "=r"(s), "=r"(m)
        : "0"(s), "1"(m), "r"(dst)
        : "$2", "$3", "$7", "memory"
    );
    dst[8] = m;
}

asm("\t.globl\tmatrix_scale\nmatrix_scale = gtmenu_matrix_scale\n");
