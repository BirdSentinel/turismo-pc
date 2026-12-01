/* Loads a render context's light matrix and light colour matrix into the GTE. */
#include "camera_view.h"

void gte_load_light_matrices(RenderCtx *ctx)
{
    register unsigned int v0 __asm__("$2");
    register unsigned int v1 __asm__("$3");

    v0 = ctx->light_mat[0];
    v1 = ctx->light_mat[1];
    __asm__ volatile ("ctc2 %0, $8" : : "r"(v0));
    v0 = ctx->light_mat[2];
    __asm__ volatile ("ctc2 %0, $9" : : "r"(v1));
    v1 = ctx->light_mat[3];
    __asm__ volatile ("ctc2 %0, $10" : : "r"(v0));
    v0 = ctx->light_mat[4];
    __asm__ volatile ("ctc2 %0, $11" : : "r"(v1));
    __asm__ volatile ("ctc2 %0, $12" : : "r"(v0));

    v0 = ctx->color_mat[0];
    v1 = ctx->color_mat[1];
    __asm__ volatile ("ctc2 %0, $16" : : "r"(v0));
    v0 = ctx->color_mat[2];
    __asm__ volatile ("ctc2 %0, $17" : : "r"(v1));
    v1 = ctx->color_mat[3];
    __asm__ volatile ("ctc2 %0, $18" : : "r"(v0));
    v0 = ctx->color_mat[4];
    __asm__ volatile ("ctc2 %0, $19" : : "r"(v1));
    __asm__ volatile ("ctc2 %0, $20" : : "r"(v0));
}

asm("\t.globl\tgte_load_clip_planes\ngte_load_clip_planes = gte_load_light_matrices\n");
