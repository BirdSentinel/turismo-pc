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

void copy_camera(CopyCameraTarget *a0, CopyCameraSource *a1)
{
    register int t0 __asm__("$2");
    register int t1 __asm__("$3");

    a0->src = a1;
    t0 = a1->m1[0]; t1 = a1->m1[1];
    a0->m1[0] = t0; t0 = a1->m1[2];
    a0->m1[1] = t1; t1 = a1->m1[3];
    a0->m1[2] = t0; t0 = a1->m1[4];
    a0->m1[3] = t1; a0->m1[4] = t0;
    t0 = a1->m2[0]; t1 = a1->m2[1];
    a0->m2[0] = t0; t0 = a1->m2[2];
    a0->m2[1] = t1; t1 = a1->m2[3];
    a0->m2[2] = t0; t0 = a1->m2[4];
    a0->m2[3] = t1; a0->m2[4] = t0;
    t0 = a1->near_z; t1 = a1->far_z;
    a0->near_z = t0; a0->far_z = t1;
    t0 = a1->center_x; t1 = a1->center_y;
    t0 <<= 16;
    a0->screen_center_x = t0;
    __asm__("" : : : "memory");
    t1 <<= 16;
    a0->screen_center_y = t1;
    t1 = a1->proj_dist; t0 = a1->viewport_w;
    a0->proj_dist = t1; t1 = a1->viewport_h;
    a0->viewport_w = t0; a0->viewport_h = t1;
}
