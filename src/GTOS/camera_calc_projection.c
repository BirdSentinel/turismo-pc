/* Recomputes a camera's window size and screen scale from its window corners and projection distance. */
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

void camera_calc_h_planes(CameraView *);
void camera_calc_v_planes(CameraView *);

void camera_calc_projection(CameraView *view)
{
    int scale, lz;
    long long sq;

    view->w = view->x1 - view->x0;
    view->h = view->y1 - view->y0;
    camera_calc_h_planes(view);
    camera_calc_v_planes(view);
    scale = (view->dist << 13) / view->w;
    sq = (long long)scale * scale;
    view->far_z = 32767;
    view->near_z = (view->dist >> 1) + 1;
    view->scale = scale;
    view->scale_sq = (int)(sq >> 12);
    /* GTE LZCS in, LZCR out: the count of leading zeros */
    __asm__ volatile (
        "mtc2 %1, $30\n\t"
        "nop\n\t"
        "nop\n\t"
        "mfc2 %0, $31"
        : "=r"(lz)
        : "r"(scale)
    );
    view->scale_log2 = 31 - lz;
}
