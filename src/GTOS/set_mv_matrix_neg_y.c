/* Render context: loads mat with its second row negated as the GTE rotation and stores it as ctx->mv_mat. */
void gte_set_rot_neg_y();

void set_mv_matrix_neg_y(int ctx, int mat)
{
    int r0;
    int r1;
    int r2;
    int r3;
    int r4;

    gte_set_rot_neg_y(mat);
    __asm__ volatile ("cfc2 %0, $0" : "=r"(r0));
    __asm__ volatile ("cfc2 %0, $1" : "=r"(r1));
    *(int *)(ctx + 0x60) = r0;
    __asm__ volatile ("cfc2 %0, $2" : "=r"(r2));
    *(int *)(ctx + 0x64) = r1;
    __asm__ volatile ("cfc2 %0, $3" : "=r"(r3));
    *(int *)(ctx + 0x68) = r2;
    __asm__ volatile ("cfc2 %0, $4" : "=r"(r4));
    *(int *)(ctx + 0x6c) = r3;
    *(int *)(ctx + 0x70) = r4;
}
