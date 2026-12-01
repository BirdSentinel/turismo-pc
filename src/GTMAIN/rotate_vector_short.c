#include <sys/types.h>
#include <libgte.h>
#include <inline_c.h>

void rotate_vector_short(SVECTOR *out, const MATRIX *matrix, const SVECTOR *in)
{
    int y;

    __asm__ volatile (
        "lw $2, 0(%0); lw $3, 4(%0); ctc2 $2, $0;"
        "lw $2, 8(%0); ctc2 $3, $1;"
        "lw $3, 12(%0); ctc2 $2, $2;"
        "lw $2, 16(%0); ctc2 $3, $3; ctc2 $2, $4"
        : : "r"(matrix) : "$2", "$3");
    gte_ldv0(in);
    __asm__ volatile ("nop; nop; c2 0x486012");
    __asm__ volatile ("swc2 $9, 0(%0)" : : "r"(out) : "memory");
    __asm__ volatile ("mfc2 %0, $10" : "=r"(y));
    __asm__ volatile ("swc2 $11, 4(%0)" : : "r"(out) : "memory");
    out->vy = y;
}
asm("\t.globl\tmatrix_mul_svec\nmatrix_mul_svec = rotate_vector_short\n");
