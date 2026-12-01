/* Loads a context's model matrix into the GTE with its Y row negated, and keeps the
 * negated matrix as the context's model matrix. */
#include "camera_view.h"

void gte_set_rot_mat_neg_y();
void gtmenu_set_mv_matrix_neg_y(RenderCtx *ctx, short *m)
{
    int w0;
    int w1;
    int w2;
    int w3;
    int w4;

    gte_set_rot_mat_neg_y(m);
    __asm__ volatile ("cfc2 %0, $0" : "=r"(w0));
    __asm__ volatile ("cfc2 %0, $1" : "=r"(w1));
    ctx->mv_mat[0] = w0;
    __asm__ volatile ("cfc2 %0, $2" : "=r"(w2));
    ctx->mv_mat[1] = w1;
    __asm__ volatile ("cfc2 %0, $3" : "=r"(w3));
    ctx->mv_mat[2] = w2;
    __asm__ volatile ("cfc2 %0, $4" : "=r"(w4));
    ctx->mv_mat[3] = w3;
    ctx->mv_mat[4] = w4;
}

asm("\t.globl\tset_mv_matrix_neg_y\nset_mv_matrix_neg_y = gtmenu_set_mv_matrix_neg_y\n");
