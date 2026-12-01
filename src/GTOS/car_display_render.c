/* Draws a car model in the showroom view: the car, its mirror image below the floor (flags & 1)
 * and a shaded floor disc over a cleared screen (flags & 2; flags & 4 skips the clear). */
#include <sys/types.h>
#include <libgte.h>
#include "gt_render.h"
#if defined(VERSION_US) || defined(VERSION_EU)
#ifndef GTMAIN_CAR_DISPLAY
#include "texture_sprite.h"
extern char g_gtos_loc_strings_buf[];
TextureSprite g_gtos_car_banner_sprites[4] = {
    { 0x1e, 0, 0x7ff80000, 256, 48, (48 << 16) | 256 },
    { 0x1e, 0, 0x7ff93000, 256, 48, (48 << 16) | 256 },
    { 0x1e, 0, 0x7ffa6000, 256, 48, (48 << 16) | 256 },
    { 0x1e, 0, 0x7ffb9000, 256, 48, (48 << 16) | 256 },
};
#endif
short car_display_pitch = -96;
short car_display_wheel_bank = 0;
unsigned int car_display_bg_rect[2] = { 0, 0x00f00140 };
#ifndef GTMAIN_CAR_DISPLAY
char *g_gtos_opt_on_off_labels[2] = { g_gtos_loc_strings_buf + 5, g_gtos_loc_strings_buf + 0 };
char *g_gtos_opt_tire_damage_labels[3] = { g_gtos_loc_strings_buf + 0x1f33, g_gtos_loc_strings_buf + 0x1f3b, g_gtos_loc_strings_buf + 0x1f42 };
char *g_gtos_opt_handicap_labels[3] = { g_gtos_loc_strings_buf + 0x1f2b, g_gtos_loc_strings_buf + 0x1f49, g_gtos_loc_strings_buf + 0x1f51 };
char *g_gtos_opt_2p_laps_labels[10] = {
    g_gtos_loc_strings_buf + 0x22bb, g_gtos_loc_strings_buf + 0x22c4, g_gtos_loc_strings_buf + 0x22ce, g_gtos_loc_strings_buf + 0x22d8,
    g_gtos_loc_strings_buf + 0x22e2, g_gtos_loc_strings_buf + 0x22ec, g_gtos_loc_strings_buf + 0x22f7, g_gtos_loc_strings_buf + 0x2302,
    g_gtos_loc_strings_buf + 0x230d, g_gtos_loc_strings_buf + 0x2318,
};
asm("\t.globl\tg_gtos_opt_on_off_labels_west\ng_gtos_opt_on_off_labels_west = g_gtos_opt_on_off_labels\n");
#endif
#else
extern short car_display_pitch;
extern short car_display_wheel_bank;
extern unsigned int car_display_bg_rect[];
#endif

extern unsigned int *g_gtos_gpu_pkt_ptr;
extern char identity_matrix[];
extern short gt_sin_tbl[];
extern short gt_cos_tbl[];

void *add_draw_mode(unsigned int *, unsigned short);
void *add_rect_f4(unsigned int *, unsigned int *, unsigned int);
void camera_build_frustum(void *);
void transform_init(int);
void rotation_from_yxz(short *, int, int, int);
void rotate_vector_long(int *, int *, int *);
void camera_build_view_rotation(char *, char *);
void set_camera(int, int);
void set_depth_cue(int, int, int, int);
int car_body_render(void *, void *, int);
void car_wheels_render(void *, void *, int, int, int);
void car_shadow_render(void *, void *);
void matrix_neg_y(unsigned int *, unsigned int *);
void set_rot_matrix_neg_y(unsigned int *);

typedef struct {
    short x0;
    short y0;
    short x1;
    short y1;
    short cx;
    short cy;
    short dist;
    short margin_x;
    short margin_y;
    short before_pos_padding[51];
    int pos[3];
    int before_rot_padding[2];
    short rot[10];
    unsigned int cam_mat[5];
    int tail_padding;
} CamCfg;

/* The head of a car model: its wheels (as car_wheels_render reads them), its shadow mesh
 * and the body's level-of-detail table. */
typedef struct {
    int lead_padding[4];
    SVECTOR wheel_pos[4];
    short front_w;
    short front_r;
    short rear_w;
    short rear_r;
    void *shadow;
    int body;
} CarModel;

typedef struct {
    int lead_padding[6];
    int ofx;
    int ofy;
    unsigned short dist;
    short after_proj_padding;
    char before_obj_padding[828];
    int obj_x;
    int obj_y;
    int obj_z;
    int pad36c[2];
    unsigned int obj_mat[5];
    unsigned int uv_clut_base;
    short flip_cull;
    short env_shift;
    unsigned int env_mask;
    unsigned int env_clut_tp;
    short gte_off_x;
    short gte_off_y;
    short env_fade;
    short pad39e;
    void *ot;
    void *pkt;
    unsigned short clut;
    unsigned short tpage;
} ScratchCtx;

void car_display_render(int ot, int cx, int cy, int yaw, void *model, int tpage, unsigned short clut, int env_tpage, unsigned short env_clut, int dist, int flags)
{
    CamCfg cfg;
    CamCfg *cfgp = &cfg;
    ScratchCtx *sp = (ScratchCtx *)0x1f800000;
    CarModel *car = model;
    int car_y;

    cfg.x0 = 0;
    cfg.y0 = 0;
    cfg.x1 = 320;
    cfg.y1 = 240;
    cfg.cx = cx;
    cfg.cy = cy;
    cfg.dist = dist;
    cfg.margin_x = 64;
    cfg.margin_y = 64;

    camera_build_frustum(cfgp);
    camera_build_frustum(cfgp);
    transform_init((int)cfg.pos);
    rotation_from_yxz(cfg.rot, (short)(yaw + 2048), car_display_pitch, 0);
    cfg.pos[0] = 0;
    cfg.pos[1] = 0xcccc;
    cfg.pos[2] = -0xc0000;
    rotate_vector_long(cfg.pos, (int *)cfg.rot, cfg.pos);
    camera_build_view_rotation((char *)cfgp, identity_matrix);
    set_camera(0x1f800000, (int)cfgp);
    set_depth_cue(0x1f800000, 0, 256, 0);

    {
        unsigned int h = sp->dist;
        int ofx = sp->ofx;
        int ofy;
        __asm__ volatile ("ctc2 %0, $26" : : "r"(h));
        ofy = sp->ofy;
        __asm__ volatile (".set noreorder\n\tctc2 %0, $24" : : "r"(ofx));
        __asm__ volatile ("ctc2 %0, $25\n\t.set reorder" : : "r"(ofy));
    }

    sp->env_clut_tp = ((env_tpage | 0x20) << 16) | env_clut;
    sp->uv_clut_base = clut << 16;
    sp->gte_off_x = 64;
    sp->gte_off_y = 64;
    sp->env_fade = 0;
    sp->env_mask = 0x10000000;
    sp->env_shift = 6;
    transform_init((int)&sp->obj_x);

    car_y = (car->front_r - car->wheel_pos[0].vy) << 4;
    sp->obj_y = car_y;
    sp->flip_cull = 0;
    sp->ot = (void *)ot;
    car_body_render((void *)0x1f800000, &car->body, 1);
    sp->clut = clut;
    sp->tpage = tpage;
    car_wheels_render((void *)0x1f800000, car, car_display_wheel_bank, 0, 0);

    sp->obj_y = 0;
    car_shadow_render((void *)sp, car->shadow);

    if (flags & 1) {
        sp->obj_y = -car_y;
        matrix_neg_y(sp->obj_mat, sp->obj_mat);
        sp->flip_cull = -1;
        sp->ot = (void *)(ot + 8192);
        car_body_render((void *)0x1f800000, &car->body, 1);
        sp->clut = clut;
        sp->tpage = tpage;
        car_wheels_render((void *)0x1f800000, car, car_display_wheel_bank, 0, 0);
    }

    if (flags & 2) {
        int nx, ny, nz;
        int ax, ay;
        int lzc, bits, shift;
        unsigned int centre_sxy, prev_sxy;
        unsigned int *pkt;
        unsigned int *ot_disc;
        unsigned int *mat_p;
        int i;

        rotation_from_yxz(cfg.rot, 0, car_display_pitch, 0);
        cfg.pos[0] = 0;
        cfg.pos[1] = 0xcccc;
        cfg.pos[2] = -0xc0000;
        rotate_vector_long(cfg.pos, (int *)cfg.rot, cfg.pos);
        camera_build_view_rotation((char *)cfgp, identity_matrix);

        mat_p = cfg.cam_mat;
        nx = cfg.pos[0];
        ny = cfg.pos[1];
        nz = cfg.pos[2];
        nx = -nx;
        ny = -ny;
        nz = -nz;
        __asm__ ("" : "=r"(nx) : "0"(nx));
        __asm__ ("" : "=r"(ny) : "0"(ny));
        __asm__ ("" : "=r"(nz) : "0"(nz));
        ot_disc = (unsigned int *)(ot + 4096);
        ax = nx < 0 ? -nx : nx;
        ay = ny < 0 ? -ny : ny;
        ax |= ay;
        ay = nz < 0 ? -nz : nz;
        ax |= ay;

        __asm__ volatile (
            "mtc2 %1, $30\n\t"
            "nop\n\t"
            "nop\n\t"
            "mfc2 %0, $31"
            : "=r"(lzc) : "r"(ax));
        bits = 31 - lzc;
        if (bits < 18) {
            bits = 18;
        }
        {
            int excess = bits - 18;
            bits -= 12;
            if (bits < 0) {
                bits = 0;
            }
            nx >>= bits;
            ny >>= bits;
            nz >>= bits;
            shift = excess;
        }

        __asm__ volatile (
            ".set noreorder\n\t"
            "mtc2 %0, $0\n\t"
            "mtc2 %1, $1\n\t"
            ".set reorder"
            : : "r"((nx & 0xffff) | (ny << 16)), "r"(nz));
        set_rot_matrix_neg_y(mat_p);
        __asm__ volatile ("nop; nop; c2 0x486012");
        __asm__ volatile (
            "mfc2 %0, $25\n\t"
            "mfc2 %1, $26\n\t"
            "mfc2 %2, $27"
            : "=r"(nx), "=r"(ny), "=r"(nz));
        __asm__ volatile (
            ".set noreorder\n\t"
            "ctc2 %0, $5\n\t"
            "ctc2 %1, $6\n\t"
            "ctc2 %2, $7\n\t"
            ".set reorder"
            : : "r"(nx), "r"(ny), "r"(nz));

        __asm__ volatile (
            ".set noreorder\n\t"
            "mtc2 %0, $0\n\t"
            "mtc2 %0, $1\n\t"
            "nop\n\t"
            "nop\n\t"
            "c2 0x180001\n\t"
            ".set reorder"
            : : "r"(0));
        nx = gt_cos_tbl[-1024] >> shift;
        nz = gt_cos_tbl[0] >> shift;
        nx &= 0xffff;
        GTE_MFC2(14, centre_sxy);
        __asm__ volatile (
            ".set noreorder\n\t"
            "mtc2 %0, $0\n\t"
            "mtc2 %1, $1\n\t"
            "nop\n\t"
            "nop\n\t"
            "c2 0x180001\n\t"
            ".set reorder"
            : : "r"(nx), "r"(nz));
        pkt = g_gtos_gpu_pkt_ptr;
        nx = gt_cos_tbl[-960] >> shift;
        nz = gt_cos_tbl[64] >> shift;
        nx &= 0xffff;
        GTE_MFC2(14, prev_sxy);

        for (i = 64; i <= 4096; ) {
            unsigned int cur_sxy;
            int idx;
            unsigned int ot_next;
            unsigned int sh;
            __asm__ volatile (
                ".set noreorder\n\t"
                "mtc2 %0, $0\n\t"
                "mtc2 %1, $1\n\t"
                "nop\n\t"
                "nop\n\t"
                "c2 0x180001\n\t"
                ".set reorder"
                : : "r"(nx), "r"(nz));
            i += 64;
            idx = i & 0xfff;
            nx = gt_sin_tbl[idx] >> shift;
            nz = gt_sin_tbl[idx + 1024] >> shift;
            nx &= 0xffff;
            cur_sxy = prev_sxy;
            GTE_MFC2(14, prev_sxy);
            pkt[0] = 0x06000000;
            pkt[4] = cur_sxy;
            pkt[1] = 0x32404040;
            pkt[2] = centre_sxy;
            pkt[3] = 0;
            pkt[5] = 0;
            pkt[6] = prev_sxy;
            sh = (unsigned int)pkt << 8;
            __asm__ volatile ("lwl %0, %1" : "=r"(ot_next) : "m"(*((char *)ot_disc + 2)));
            __asm__ volatile ("swl %0, 2(%1)" : : "r"(sh), "r"(ot_disc) : "memory");
            __asm__ volatile ("swl %0, %1" : : "r"(ot_next), "m"(*((char *)pkt + 2)) : "memory");
            pkt += 7;
        }
        g_gtos_gpu_pkt_ptr = pkt;
        add_draw_mode(ot_disc, 544);
        if (!(flags & 4)) {
            add_rect_f4(ot_disc, car_display_bg_rect, 0x02000000);
            add_draw_mode(ot_disc, 512);
        }
        add_draw_mode((unsigned int *)(ot + 4096), 576);
    }
}
