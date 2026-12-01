/* Loads a model matrix into the GTE with its Y row negated, and keeps the
 * negated rotation in the render context's model matrix at 0x60. */
void gte_load_matrix_neg_y();
void gtmain_set_mv_matrix_neg_y(int ctx, int m)
{
    int w0;
    int w1;
    int w2;
    int w3;
    int w4;

    gte_load_matrix_neg_y(m);
    __asm__ volatile ("cfc2 %0, $0" : "=r"(w0));
    __asm__ volatile ("cfc2 %0, $1" : "=r"(w1));
    *(int *)(ctx + 0x60) = w0;
    __asm__ volatile ("cfc2 %0, $2" : "=r"(w2));
    *(int *)(ctx + 0x64) = w1;
    __asm__ volatile ("cfc2 %0, $3" : "=r"(w3));
    *(int *)(ctx + 0x68) = w2;
    __asm__ volatile ("cfc2 %0, $4" : "=r"(w4));
    *(int *)(ctx + 0x6c) = w3;
    *(int *)(ctx + 0x70) = w4;
}
asm("\t.globl\tset_mv_matrix_neg_y\nset_mv_matrix_neg_y = gtmain_set_mv_matrix_neg_y\n");
