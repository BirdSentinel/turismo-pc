/* Draws the rear-view mirror: a 110x32 view looking back from the active camera, with the sky,
   the course and the cars behind, framed by two outlines. */
#include "camera_setup.h"
#include "race_camera.h"
#include "vector_math.h"

/* The first 0xb8 bytes of a camera, as camera_build_frustum, camera_build_view_rotation and
   set_camera read them. */
typedef struct {
    short viewport[60];
    Vec3i pos;
    int after_pos_padding[2];
    MATRIX mat;
    int padac[3];
} MirrorCamera;

/* The render context set_camera fills; the GTE's screen offset and projection distance. */
typedef struct {
    char lead_padding[0x18];
    int ofx;
    int ofy;
    unsigned short proj_dist;
    char before_ot_padding[0x304 - 0x22];
    unsigned int *ot;
} MirrorView;

extern char g_gtmain_mirror_outer_frame_rect[];
extern char g_gtmain_mirror_inner_frame_rect[];
extern short k_gtmain_z_flip_matrix[];
extern int g_gtmain_ot_cur_prio4_mirror;
extern int g_gtmain_active_camera_ptr;
extern int g_gtmain_front_buffer_idx;
extern char g_gtmain_camera_view_basis[];
void draw_sky_backdrop();
void draw_mirror_cars();
int draw_course_blocks();
int gtmain_add_draw_area();
int draw_rect_outline();
int gtmain_matrix_mul();
int *vector_add();
void set_camera();

int draw_rear_view_mirror(MirrorView *view)
{
    MirrorCamera cam;
    short *vp;
    RaceCamera *base;
    Vec3i *pos;
    int buf_y;
    unsigned int h;
    int ofx;
    int ofy;

    vp = cam.viewport;
    vp[0] = 0;
    vp[1] = 0;
    vp[2] = 0x6e;
    vp[3] = 0x20;
    vp[4] = 0x37;
    vp[5] = 0x10;
    vp[6] = 0x37;
    vp[7] = 8;
    vp[8] = 8;
    camera_build_frustum(vp);
    base = (RaceCamera *)g_gtmain_active_camera_ptr;
    rotation_from_yxz((short *)&cam.mat, 0, -32, 0);
    gtmain_matrix_mul(&cam.mat, &cam.mat, k_gtmain_z_flip_matrix);
    gtmain_matrix_mul(&cam.mat, &base->mat, &cam.mat);
    pos = &base->pos;
    cam.pos.y = 0x3333;
    cam.pos.x = 0;
    cam.pos.z = 0x8000;
    rotate_vector_long(&cam.pos.x, (short *)&base->mat, &cam.pos.x);
    vector_add(&cam.pos, &cam.pos, pos);
    camera_build_view_rotation(vp, g_gtmain_camera_view_basis);
    set_camera(view, vp);
    h = view->proj_dist;
    ofx = view->ofx;
    __asm__ volatile ("ctc2 %0, $26" : : "r"(h));
    ofy = view->ofy;
    __asm__ volatile ("ctc2 %0, $24" : : "r"(ofx));
    __asm__ volatile (".set noreorder\n\tctc2 %0, $25\n\t.set reorder" : : "r"(ofy));
    buf_y = -(g_gtmain_front_buffer_idx == 0) & 0xf0;
    gtmain_add_draw_area(g_gtmain_ot_cur_prio4_mirror, buf_y << 11, buf_y << 10, (buf_y + 0xef) << 10 | 0x13f);
    view->ot = (unsigned int *)(g_gtmain_ot_cur_prio4_mirror + 0x4180);
    draw_sky_backdrop(view);
    draw_course_blocks(view, g_gtmain_ot_cur_prio4_mirror, 1);
    draw_mirror_cars(view, g_gtmain_ot_cur_prio4_mirror);
    draw_rect_outline(g_gtmain_ot_cur_prio4_mirror, g_gtmain_mirror_outer_frame_rect, 0);
    draw_rect_outline(g_gtmain_ot_cur_prio4_mirror, g_gtmain_mirror_inner_frame_rect, 0);
    return gtmain_add_draw_area(g_gtmain_ot_cur_prio4_mirror + 0x4184, (buf_y + 14) << 11 | 0x69, (buf_y + 14) << 10 | 0x69, (buf_y + 0x2d) << 10 | 0xd6);
}
