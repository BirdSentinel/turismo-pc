#include <sys/types.h>
#include <libgte.h>
#include "gt_render.h"

typedef struct {
    short car_index;
    unsigned char color_index;
    unsigned char before_clut_padding;
    unsigned short clut;
    unsigned short tpage;
    void *car;
    unsigned char padC[64];
} CarPreviewSlot;

struct CarPreviewViewportRect {
    unsigned short x;
    short y;
    short w;
    short h;
} __attribute__((aligned(4)));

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

typedef struct {
    char lead_padding[18];
    short y_lo;
    char between_bounds_padding[30];
    short y_hi;
    char before_shadow_padding[4];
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

extern short g_gtmenu_showroom_color_idx;
extern unsigned short g_gtmenu_showroom_car_yaw;
extern short g_gtmenu_showroom_cam_pitch;
extern short g_gtmenu_showroom_cam_zoom;
extern char g_gtmenu_showroom_render_active;
extern int g_gtmenu_showroom_car_shine;
extern char k_gtmenu_identity_rot_mat[];
extern short rsin_tbl[];
extern short k_gtmenu_rcos_table[];
extern CarPreviewSlot g_gtmenu_car_preview_slots[16];
extern struct CarPreviewViewportRect g_gtmenu_car_preview_viewport;
extern int g_gtmenu_car_preview_flags;
extern unsigned int *g_gtmenu_pkt_ptr;

int get_car_preview_ot_us(void);
void *emit_tpage_prim(unsigned int *, unsigned short);
void camera_build_frustum(int);
void transform_init(int);
void rotation_from_yxz(short *, int, int, int);
void rotate_vector_long(int *, int *, int *);
void camera_build_view_rotation(char *, char *);
void set_camera(int, int);
void set_depth_cue(int, int, int, int);
int draw_car_body_3d();
void draw_car_wheels_3d();
void car_shadow_render();
void gte_load_rot_mat_neg_y(unsigned int *);

int car_preview_draw(int preview_slot)
{
    CamCfg cfg;
    CamCfg *cfgp = &cfg;
    int *pos = cfg.pos;
    ScratchCtx *sp = (ScratchCtx *)0x1f800000;
    CarModel *car;
    int ot_base = get_car_preview_ot_us();

    if (g_gtmenu_showroom_render_active != 0) {
        int nx, ny, nz;
        int ax, ay;
        int lzc, bits, shift;
        unsigned int c_sxy, prev_sxy;
        unsigned int *pkt;
        unsigned int *ot_disc;
        unsigned int *mat_p;
        int i;
        unsigned short clut;
        int car_y;

        {
            int y = g_gtmenu_car_preview_viewport.y;
            unsigned short x = g_gtmenu_car_preview_viewport.x;
            short w = g_gtmenu_car_preview_viewport.w;
            int h = (unsigned short)g_gtmenu_car_preview_viewport.h;
            cfg.margin_x = 16;
            cfg.margin_y = 16;
            cfg.x1 = x + w;
            cfg.y1 = y + h;
            cfg.x0 = x;
            cfg.y0 = y;
            cfg.cx = x + w / 2;
            cfg.cy = y + (short)h / 2;
        }
        cfg.dist = g_gtmenu_showroom_cam_zoom;

        camera_build_frustum((int)cfgp);
        camera_build_frustum((int)cfgp);
        transform_init((int)pos);
        rotation_from_yxz(cfg.rot, (short)(g_gtmenu_showroom_car_yaw + 2048), g_gtmenu_showroom_cam_pitch, 0);
        pos[0] = 0;
        pos[1] = 0xcccc;
        pos[2] = -0xc0000;
        rotate_vector_long(pos, (int *)cfg.rot, pos);
        camera_build_view_rotation((char *)cfgp, k_gtmenu_identity_rot_mat);
        set_camera(0x1f800000, (int)cfgp);
        set_depth_cue(0x1f800000, 0, 256, 0);

        {
            unsigned int h = sp->dist;
            int ofx = sp->ofx;
            int ofy;
            __asm__ volatile ("ctc2 %0, $26" : : "r"(h));
            ofy = sp->ofy;
            __asm__ volatile ("ctc2 %0, $24" : : "r"(ofx));
            __asm__ volatile ("ctc2 %0, $25" : : "r"(ofy));
        }

        clut = g_gtmenu_car_preview_slots[g_gtmenu_showroom_color_idx].clut;
        sp->env_clut_tp = 0x003f7968;
        sp->env_mask = g_gtmenu_car_preview_flags;
        sp->env_shift = 6;
        sp->gte_off_x = 64;
        sp->gte_off_y = 64;
        sp->env_fade = g_gtmenu_showroom_car_shine;
        sp->uv_clut_base = clut << 16;
        transform_init((int)&sp->obj_x);

        car = (CarModel *)g_gtmenu_car_preview_slots[0].car;
        car_y = (car->y_hi - car->y_lo) << 4;
        sp->flip_cull = 0;
        sp->ot = (void *)ot_base;
        sp->obj_y = car_y;
        draw_car_body_3d((void *)0x1f800000, &car->body, 1);

        sp->clut = g_gtmenu_car_preview_slots[g_gtmenu_showroom_color_idx].clut;
        sp->tpage = g_gtmenu_car_preview_slots[g_gtmenu_showroom_color_idx].tpage;
        draw_car_wheels_3d((void *)0x1f800000, car, 0, 0, 0);

        sp->obj_y = 0;
        car_shadow_render((void *)0x1f800000, car->shadow);

        rotation_from_yxz(cfg.rot, 0, g_gtmenu_showroom_cam_pitch, 0);
        pos[0] = 0;
        pos[1] = 0xcccc;
        pos[2] = -0xc0000;
        rotate_vector_long(pos, (int *)cfg.rot, pos);
        camera_build_view_rotation((char *)cfgp, k_gtmenu_identity_rot_mat);

        mat_p = cfg.cam_mat;
        ot_disc = (unsigned int *)(ot_base + 512);
        nx = pos[0];
        ny = pos[1];
        nz = pos[2];
        nx = -nx;
        ny = -ny;
        nz = -nz;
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
        {
            int t = 18;
            bits = 31 - lzc;
            if (bits < t) {
                bits = t;
            }
            t = bits - t;
            bits -= 12;
            if (bits < 0) {
                bits = 0;
            }
            nx >>= bits;
            ny >>= bits;
            nz >>= bits;
            shift = t;
        }

        __asm__ volatile (
            ".set noreorder\n\t"
            "mtc2 %0, $0\n\t"
            "mtc2 %1, $1\n\t"
            ".set reorder"
            : : "r"((nx & 0xffff) | (ny << 16)), "r"(nz));
        gte_load_rot_mat_neg_y(mat_p);
        __asm__ volatile ("nop; nop; c2 0x486012");
        __asm__ volatile (
            "mfc2 %0, $25\n\t"
            "mfc2 %1, $26\n\t"
            "mfc2 %2, $27"
            : "=r"(nx), "=r"(ny), "=r"(nz));
        __asm__ volatile (
            "ctc2 %0, $5\n\t"
            "ctc2 %1, $6\n\t"
            "ctc2 %2, $7"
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
        nx = ((short *)k_gtmenu_identity_rot_mat)[10] >> shift;
        nz = ((short *)k_gtmenu_identity_rot_mat)[1034] >> shift;
        nx &= 0xffff;
        GTE_MFC2(14, c_sxy);
        __asm__ volatile (
            ".set noreorder\n\t"
            "mtc2 %0, $0\n\t"
            "mtc2 %1, $1\n\t"
            "nop\n\t"
            "nop\n\t"
            "c2 0x180001\n\t"
            ".set reorder"
            : : "r"(nx), "r"(nz));
        nx = ((short *)k_gtmenu_identity_rot_mat)[74] >> shift;
        nz = ((short *)k_gtmenu_identity_rot_mat)[1098] >> shift;
        pkt = g_gtmenu_pkt_ptr;
        nx &= 0xffff;
        GTE_MFC2(14, prev_sxy);

        i = 64;
        {
            short *sinp = rsin_tbl;
            short *cosp = k_gtmenu_rcos_table;
            unsigned int tag = 0x06000000;
            unsigned int col = 0x32404040;
            do {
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
            nx = sinp[idx] >> shift;
            nz = cosp[idx] >> shift;
            nx = (nx * 2867) >> 12;
            nz = (nz * 2867) >> 12;
            nx &= 0xffff;
            cur_sxy = prev_sxy;
            GTE_MFC2(14, prev_sxy);
            pkt[4] = cur_sxy;
            pkt[0] = tag;
            pkt[1] = col;
            pkt[2] = c_sxy;
            pkt[3] = 0;
            pkt[5] = 0;
            pkt[6] = prev_sxy;
            sh = (unsigned int)pkt << 8;
            __asm__ volatile ("lwl %0, %1" : "=r"(ot_next) : "m"(*((char *)ot_disc + 2)));
            __asm__ volatile ("swl %0, 2(%1)" : : "r"(sh), "r"(ot_disc) : "memory");
            __asm__ volatile ("swl %0, %1" : : "r"(ot_next), "m"(*((char *)pkt + 2)) : "memory");
            pkt += 7;
        } while (i <= 4096);
        }
        g_gtmenu_pkt_ptr = pkt;
        emit_tpage_prim(ot_disc, 544);
    }
}
