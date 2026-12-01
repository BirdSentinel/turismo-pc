#include <sys/types.h>
#include <libgte.h>

typedef struct {
    int xz[4][2];
    int y0;
    int y1;
} CourseBox;

typedef struct {
    int lead_padding[3];
    int flags;
    char before_box_padding[0x44 - 0x10];
    CourseBox box[2];       /* 0x44, 0x6c */
    char before_vis_padding[0xa0 - 0x94];
    unsigned short *vis;
} CourseBlock;

typedef struct {
    int lead_padding[2];
    unsigned char *tex;
    CourseBlock *block[1];
} CourseData;

typedef struct {
    char before_frame_padding[0x20];
    unsigned short frame;
    char before_pos_padding[0x2c - 0x22];
    int x, y, z;
    char before_matrix_padding[0x40 - 0x38];
    MATRIX m;
    char before_corners_padding[0xb8 - 0x60];
    SVECTOR corner[8];
    char before_light_matrix_padding[0x360 - 0xf8];
    MATRIX lm;
    long lv[3];
    char pad38c[0x398 - 0x38c];
    short half_cam_sin;
    short half_cam_cos;
    int mode;
    char before_fog_lut_padding[0x3ac - 0x3a0];
    unsigned short *fog_lut;
    unsigned char *tex;
    unsigned int *ot;
    unsigned int *pkt;
} CourseCtx;

typedef struct {
    char before_angle_padding[0x86];
    unsigned short angle;
} CourseCar;

extern int g_gtmain_active_vis_block_idx;
extern char g_gtmain_dbg_course_stats_flag;
extern short gt_sin_tbl[];
extern int replay_mode;
extern int g_gtmain_ot_cur_prio2_hud;
extern int g_gtmain_active_camera_ptr;
extern int g_gtmain_track_nodes_ptr;
extern unsigned int *g_gtmain_prim_alloc_ptr;
extern char g_gtmain_course_fog_lut[];

void draw_course_block();
void draw_course_block_clipped();
void draw_course_block_lod();
void gte_set_translation();
void font_printf();
void font_set_face();
void gte_load_matrix_neg_y();
void gte_load_frustum_matrices();
unsigned int frustum_cull_points();

static inline int iabs(int v)
{
    return v < 0 ? -v : v;
}

static inline void pack_corner(CourseCtx *w, int k, int dx, int dz, int dy)
{
    int m, sh, n;

    int ay, az;
    m = dx < 0 ? -dx : dx;
    ay = dy < 0 ? -dy : dy;
    m |= ay;
    az = dz < 0 ? -dz : dz;
    sh = m | az;
    __asm__ volatile ("mtc2 %1, $30; nop; nop; mfc2 %0, $31" : "=r"(sh) : "r"(sh));
    sh = 19 - sh;
    n = -sh;
    if (sh < 0) {
        dx <<= n;
        dy <<= n;
        dz <<= n;
    } else {
        dx >>= sh;
        dy >>= sh;
        dz >>= sh;
    }
    w->corner[k].vx = dx;
    w->corner[k].vy = dy;
    w->corner[k].vz = dz;
}

static inline void fill_corners(CourseCtx *w, CourseBox *box)
{
    int k, px, pz, y0, y1, vx, vz, dy;

    px = w->x;
    pz = w->z;
    y0 = box->y0;
    y1 = box->y1;
    y0 -= w->y;
    y1 -= w->y;
    for (k = 0; k < 8; k++) {
        vx = box->xz[k & 3][0];
        vz = box->xz[k & 3][1];
        dy = !(k & 4) ? y0 : y1;
        pack_corner(w, k, vx - px, vz - pz, dy);
    }
}

int draw_course_blocks(CourseCtx *work, unsigned int *table, int drawMode)
{
    CourseBlock *list[3][64];
    CourseCtx *ctx;
    CourseBlock *blk;
    unsigned short *hdr, *vis;
    unsigned int r;
    int n0, n1, n2, mask, count, kind, e, c, i;
    int ox, oy, oz, t0, t1;

    unsigned int *ot = table;
    int mode = drawMode;
    CourseCtx *w = work;

    gte_set_translation(w, 0);
    gte_load_matrix_neg_y(&w->m);
    gte_load_frustum_matrices(w);
    w->pkt = g_gtmain_prim_alloc_ptr;
    w->ot = ot + 16;
    w->tex = ((CourseData *)g_gtmain_track_nodes_ptr)->tex;
    w->fog_lut = (unsigned short *)g_gtmain_course_fog_lut;
    w->half_cam_sin = (short)((unsigned short *)gt_sin_tbl)[((CourseCar *)g_gtmain_active_camera_ptr)->angle & 0xfff] / 2;
    w->half_cam_cos = (short)((unsigned short *)gt_sin_tbl)[(((CourseCar *)g_gtmain_active_camera_ptr)->angle & 0xfff) + 1024] / 2;
    w->mode = mode;
    n2 = 0;
    blk = ((CourseData *)g_gtmain_track_nodes_ptr)->block[g_gtmain_active_vis_block_idx];
    n1 = 0;
    hdr = blk->vis;
    n0 = 0;
    count = *hdr;
    mask = 0;
    vis = hdr + 1;
    ctx = w;
    for (i = 0; i < count; i++) {
        e = *vis;
        kind = e >> 14;
        e &= 0x3fff;
        blk = ((CourseData *)g_gtmain_track_nodes_ptr)->block[e];
        mask |= blk->flags;
        vis++;
        fill_corners(w, mode == 0 ? &blk->box[0] : &blk->box[1]);
        r = frustum_cull_points(w, w->corner, 8);
        if (r & 0x1f) {
            c = 2;
        } else {
            unsigned int clip = r >> 16;
            clip &= 0x3f;
            c = clip != 0;
        }
        if (kind < 3) {
            switch (c) {
            case 0:
                if (n0 < 64) {
                    list[0][n0++] = blk;
                }
                break;
            case 1:
                if (n1 < 64) {
                    list[1][n1++] = blk;
                }
                break;
            }
        } else {
            switch (c) {
            case 0:
            case 1:
                if (n2 < 64) {
                    list[2][n2++] = blk;
                }
                break;
            }
        }
    }
    {
        int a0, a1, a2, b0, b1, b2;
        a0 = w->m.m[0][0];
        a1 = w->m.m[0][1];
        a2 = w->m.m[0][2];
        w->lm.m[0][0] = a0;
        do {
            b0 = w->m.m[1][0];
            w->lm.m[0][2] = a1;
            w->lm.m[0][1] = a2;
        } while (0);
        w->lm.m[1][0] = -b0;
        b1 = w->m.m[1][1];
        b2 = w->m.m[1][2];
        w->lm.m[1][2] = -b1;
        w->lm.m[1][1] = -b2;
    }
    {
        int c1, c2;
        int c0 = w->m.m[2][0];
        __asm__ volatile ("lw %0, %1" : "=r"(t0) : "m"(((int *)&w->m)[0]));
        c1 = w->m.m[2][1];
        c2 = w->m.m[2][2];
        w->lm.m[2][0] = c0;
        w->lm.m[2][2] = c1;
        w->lm.m[2][1] = c2;
    }
    __asm__ volatile ("lw %0, %1" : "=r"(t1) : "m"(((int *)&w->m)[1]));
    __asm__ volatile ("ctc2 %0, $8" : : "r"(t0));
    __asm__ volatile ("lw %0, %1" : "=r"(t0) : "m"(((int *)&w->m)[2]));
    __asm__ volatile ("ctc2 %0, $9" : : "r"(t1));
    __asm__ volatile ("lw %0, %1" : "=r"(t1) : "m"(((int *)&w->m)[3]));
    __asm__ volatile ("ctc2 %0, $10" : : "r"(t0));
    __asm__ volatile ("lw %0, %1" : "=r"(t0) : "m"(((int *)&w->m)[4]));
    __asm__ volatile ("ctc2 %0, $11" : : "r"(t1));
    __asm__ volatile ("ctc2 %0, $12" : : "r"(t0));
    {
        int x = w->x, y = w->y, z = w->z;
        int dx, dy, dz;
        ox = x & 0xfff00000;
        oy = y & 0xfff00000;
        oz = z & 0xfff00000;
        dx = (x - ox) >> 8;
        dy = (y - oy) >> 8;
        dz = (z - oz) >> 8;
        __asm__ volatile (".set push; .set noreorder; mtc2 %0, $0; mtc2 %1, $1; .set pop" : : "r"((dx & 0xffff) | (dy << 16)), "r"(dz));
    }
    w->lm.t[0] = ox;
    w->lm.t[1] = oy;
    __asm__ volatile ("nop; nop; c2 0x4a6012");
    w->lm.t[2] = oz;
    __asm__ volatile ("swc2 $9, %0" : "=m"(w->lv[0]));
    __asm__ volatile ("swc2 $10, %0" : "=m"(w->lv[1]));
    __asm__ volatile ("swc2 $11, %0" : "=m"(w->lv[2]));
    for (i = 0; i < n1; i++) {
        draw_course_block_clipped(w, list[1][i], mode);
    }
    for (i = 0; i < n0; i++) {
        draw_course_block(w, list[0][i], mode);
    }
    if (mode == 0) {
        if (replay_mode == 1 && ctx->frame >= 0x183) {
            for (i = 0; i < n2; i++) {
                draw_course_block(w, list[2][i], 0);
            }
        } else {
            for (i = 0; i < n2; i++) {
                draw_course_block_lod(w, list[2][i]);
            }
        }
    }
    g_gtmain_prim_alloc_ptr = w->pkt;
    if (g_gtmain_dbg_course_stats_flag) {
        font_set_face(0);
        font_printf(g_gtmain_ot_cur_prio2_hud, 16, mode == 0 ? 8 : 16, "V:%2d C:%2d L:%2d B:%2d M:%08X",
                      n0, n1, n2, count, mask);
    }
    return mask;
}
