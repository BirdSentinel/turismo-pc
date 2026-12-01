/* Sets a render context's view from a camera: its window, centre, projection distance
 * and light matrices. */
#include "camera_view.h"

void render_ctx_set_camera(RenderCtx *ctx, CameraView *cam)
{
    register int t0 __asm__("$2");
    register int t1 __asm__("$3");

    ctx->camera = cam;
    t0 = cam->light_mat[0]; t1 = cam->light_mat[1];
    ctx->light_mat[0] = t0; t0 = cam->light_mat[2];
    ctx->light_mat[1] = t1; t1 = cam->light_mat[3];
    ctx->light_mat[2] = t0; t0 = cam->light_mat[4];
    ctx->light_mat[3] = t1; ctx->light_mat[4] = t0;
    t0 = cam->color_mat[0]; t1 = cam->color_mat[1];
    ctx->color_mat[0] = t0; t0 = cam->color_mat[2];
    ctx->color_mat[1] = t1; t1 = cam->color_mat[3];
    ctx->color_mat[2] = t0; t0 = cam->color_mat[4];
    ctx->color_mat[3] = t1; ctx->color_mat[4] = t0;
    t0 = cam->near_z; t1 = cam->far_z;
    ctx->near_z = t0; ctx->far_z = t1;
    t0 = cam->cx; t1 = cam->cy;
    t0 <<= 16;
    ctx->cx = t0;
    __asm__("" : : : "memory");
    t1 <<= 16;
    ctx->cy = t1;
    t1 = cam->dist; t0 = cam->w;
    ctx->dist = t1; t1 = cam->h;
    ctx->w = t0; ctx->h = t1;
}
