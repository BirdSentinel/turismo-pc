/* A camera's screen window and view volume; scale is dist / (w / 2), 4.12 fixed point. */
typedef struct {
    unsigned short x0;
    unsigned short y0;
    unsigned short x1;
    unsigned short y1;
    short cx;
    short cy;
    short dist;
    short margin_x;
    short margin_y;
    short w;
    short h;
    short after_height_padding;
    int scale;
    int scale_sq;
    int scale_log2;
    unsigned char planes_and_matrices_gap[80];
    short near_z;
    short far_z;
} CameraView;

void camera_build_horiz_planes(CameraView *);
void camera_build_vert_planes(CameraView *);

void camera_set_frustum(CameraView *view)
{
    int scale;
    int lz;

    view->w = view->x1 - view->x0;
    view->h = view->y1 - view->y0;
    camera_build_horiz_planes(view);
    camera_build_vert_planes(view);
    scale = (view->dist << 13) / view->w;
    view->far_z = 32767;
    view->near_z = (view->dist >> 1) + 1;
    view->scale = scale;
    view->scale_sq = (int)(((long long)scale * (long long)scale) >> 12);
    /* GTE LZCS in, LZCR out: the count of leading zeros */
    __asm__ volatile (
        ".set noreorder\n\t"
        "mtc2 %1, $30\n\t"
        "nop\n\t"
        "nop\n\t"
        "mfc2 %0, $31\n\t"
        ".set reorder"
        : "=r"(lz)
        : "r"(scale)
    );
    view->scale_log2 = 31 - lz;
}
