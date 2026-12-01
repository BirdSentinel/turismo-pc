/* Camera: copy a camera's matrices, screen centre, distance and size into the render context. */
typedef struct {
    unsigned char viewport_bounds_padding[8];
    short center_x;
    short center_y;
    short proj_dist;
    unsigned char padE[4];
    short viewport_w;
    short viewport_h;
    unsigned char frustum_data_padding[54];
    int m1[5];
    int m2[5];
    short near_z;
    short far_z;
} CopyCameraSource;

typedef struct {
    CopyCameraSource *src;
    short viewport_w;
    short viewport_h;
    short near_z;
    short far_z;
    unsigned char pad0C[12];
    int screen_center_x;
    int screen_center_y;
    short proj_dist;
    unsigned char transform_gap_padding[82];
    int m1[5];
    int m2[5];
} CopyCameraTarget;

void copy_camera(CopyCameraTarget *ctx, CopyCameraSource *cam)
{
    register int t0 __asm__("$2");
    register int t1 __asm__("$3");

    ctx->src = cam;
    t0 = cam->m1[0]; t1 = cam->m1[1];
    ctx->m1[0] = t0; t0 = cam->m1[2];
    ctx->m1[1] = t1; t1 = cam->m1[3];
    ctx->m1[2] = t0; t0 = cam->m1[4];
    ctx->m1[3] = t1; ctx->m1[4] = t0;
    t0 = cam->m2[0]; t1 = cam->m2[1];
    ctx->m2[0] = t0; t0 = cam->m2[2];
    ctx->m2[1] = t1; t1 = cam->m2[3];
    ctx->m2[2] = t0; t0 = cam->m2[4];
    ctx->m2[3] = t1; ctx->m2[4] = t0;
    t0 = cam->near_z; t1 = cam->far_z;
    ctx->near_z = t0; ctx->far_z = t1;
    t0 = cam->center_x; t1 = cam->center_y;
    t0 <<= 16;
    ctx->screen_center_x = t0;
    __asm__("" : : : "memory");
    t1 <<= 16;
    ctx->screen_center_y = t1;
    t1 = cam->proj_dist; t0 = cam->viewport_w;
    ctx->proj_dist = t1; t1 = cam->viewport_h;
    ctx->viewport_w = t0; ctx->viewport_h = t1;
}
