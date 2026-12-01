#include <sys/types.h>
#include <libgte.h>
#include "gt_render.h"

extern unsigned int *g_gtmenu_pkt_ptr;

extern char k_gtmenu_wheel_mesh_lod0[];
extern char k_gtmenu_wheel_mesh_lod1[];
extern char k_gtmenu_wheel_mesh_lod2[];
extern char k_gtmenu_wheel_mesh_lod3[];
extern char k_gtmenu_wheel_mesh_lod4[];
static void *k_gtmenu_wheel_mesh_lods[5] = {
    (void *)&k_gtmenu_wheel_mesh_lod0, (void *)&k_gtmenu_wheel_mesh_lod1, (void *)&k_gtmenu_wheel_mesh_lod2, (void *)&k_gtmenu_wheel_mesh_lod3,
    (void *)&k_gtmenu_wheel_mesh_lod4,
};

void gtmenu_matrix_transpose(short *, short *);
void gtmenu_matrix_mul(short *, int *, int *);
void gte_set_rot_mat_neg_y(unsigned int *);
void gtmenu_matrix_scale(short *, int *, int);
void matrix_shift_right(short *, short *, int);
void gte_load_light_matrices(unsigned int *);
void gte_rotate_svector(SVECTOR *, const MATRIX *, const SVECTOR *);

typedef struct {
    int pos[3];
    int pad[2];
    short mat[10];
} ObjXform;

typedef struct {
    short camera_ptr_lo;
    short camera_ptr_hi;
    short scr_w;
    short scr_h;
    unsigned short near_z;
    short after_near_z_padding[15];
    unsigned short pos_shift;   /* 40 */
    short mat_shift;            /* 42 */
    int cam_pos[3];             /* 44, 48, 52 */
    SVECTOR obj_cam;            /* 56 */
    short cam_mat[10];          /* 64 */
    int cam_trans[3];           /* 84, 88, 92 */
    short mv_mat[10];           /* 96 */
    int after_mv_mat_padding[33];
    short inv_mat[10];          /* 248 */
    int rel_pos[3];             /* 268, 272, 276 */
    SVECTOR rel_svec;           /* 280 */
    int after_rel_svec_padding[155];
    short flip;                 /* 908 */
    short after_flip_padding;
    int before_ot_padding[4];
    unsigned int *ot;           /* 928 */
    unsigned int *pkt;          /* 932 */
    unsigned short clut;        /* 936 */
    unsigned short tpage;       /* 938 */
    ObjXform obj_xf;            /* 940..979 */
} RenderCtx;

void gtmenu_set_mv_matrix_neg_y(RenderCtx *, short *);

void draw_car_wheel(RenderCtx *ctx, int scale, int model_idx)
{
    register RenderCtx *p1 __asm__("$19") = ctx;
    register RenderCtx *p2 __asm__("$21");
    ObjXform *xf;
    register int dx __asm__("$7");
    register int dy __asm__("$4");
    register int dz __asm__("$5");
    register int ax __asm__("$3");
    register int ay __asm__("$2");
    register int az __asm__("$2");
    int lzc, exp, bits, s;
    short *inv;
    short *obj_mat;
    short *cam_mat;
    short *mv_mat;
    short *mesh;
    int count;

    __asm__ ("" : "=r"(ctx) : "0"(ctx));
    p2 = ctx;
    {
        register int lx0 __asm__("$3") = ctx->obj_xf.pos[0];
        register int cx0 __asm__("$2") = ctx->cam_pos[0];
        dy = ctx->obj_xf.pos[1];
        dz = ctx->obj_xf.pos[2];
        dx = lx0 - cx0;
        {
            register int cy0 __asm__("$2") = ctx->cam_pos[1];
            register int cz0 __asm__("$3") = ctx->cam_pos[2];
            __asm__ volatile ("" : "=r"(dx), "=r"(cy0), "=r"(cz0) : "0"(dx), "1"(cy0), "2"(cz0));
            xf = &ctx->obj_xf;
            ctx->rel_pos[0] = dx;
            __asm__ volatile ("" : : : "memory");
            dy -= cy0;
            dz -= cz0;
            ctx->rel_pos[1] = dy;
            ctx->rel_pos[2] = dz;
        }
    }

    __asm__ volatile (
        "mtc2 %1, $30\n\t"
        "nop\n\t"
        "nop\n\t"
        "mfc2 %0, $31"
        : "=r"(lzc) : "r"(scale));
    exp = 31 - lzc;

    ax = dx;
    if (dx < 0) ax = -dx;
    ay = dy;
    if (dy < 0) ay = -dy;
    ax |= ay;
    az = dz;
    if (dz < 0) az = -dz;
    ax |= az;

    {
        register int leading_zeros __asm__("$2");
        __asm__ volatile (
            "mtc2 %1, $30\n\t"
            "nop\n\t"
            "nop\n\t"
            "mfc2 %0, $31"
            : "=r"(leading_zeros) : "r"(ax));
        bits = 31 - leading_zeros;
    }

    s = exp + 1;
    if (bits < s) {
        bits = s;
    }
    s = bits - s;
    bits -= 13;
    if (bits < 0) {
        bits = 0;
    }
    dx >>= bits;
    dy >>= bits;
    dz >>= bits;
    exp -= 12;
    p1->pos_shift = bits;
    p1->mat_shift = s;
    p2->rel_svec.vx = dx;
    p2->rel_svec.vy = dy;
    p2->rel_svec.vz = dz;

    if (exp > 0) {
        scale >>= exp;
    } else if (exp < 0) {
        scale <<= -exp;
    }

    inv = p2->inv_mat;
    obj_mat = xf->mat;
    gtmenu_matrix_transpose(inv, obj_mat);
    gtmenu_matrix_scale(inv, (int *)inv, (short)-scale);
    gte_rotate_svector(&p1->obj_cam, (const MATRIX *)inv, &p2->rel_svec);

    cam_mat = p1->cam_mat;
    gte_set_rot_mat_neg_y((unsigned int *)cam_mat);
    GTE_LWC2(0, *(unsigned int *)&p2->rel_svec.vx);
    GTE_LWC2(1, *(unsigned int *)&p2->rel_svec.vz);
    __asm__ volatile ("nop; nop; c2 0x486012");
    GTE_SWC2_V(9, p1->cam_trans[0]);
    GTE_SWC2_V(10, p1->cam_trans[1]);
    GTE_SWC2_V(11, p1->cam_trans[2]);
    {
        int tx, ty;
        __asm__ volatile (
            "lw %0, 84(%2)\n\t"
            "lw %1, 88(%2)\n\t"
            "ctc2 %0, $5\n\t"
            "lw %0, 92(%2)\n\t"
            "ctc2 %1, $6\n\t"
            "ctc2 %0, $7"
            : "=&r"(tx), "=&r"(ty)
            : "r"(p1));
    }

    mv_mat = p1->mv_mat;
    gtmenu_matrix_mul(mv_mat, (int *)cam_mat, (int *)obj_mat);
    gtmenu_matrix_scale(mv_mat, (int *)mv_mat, (short)scale);
    matrix_shift_right(mv_mat, mv_mat, s);
    gtmenu_set_mv_matrix_neg_y(p1, mv_mat);
    gte_load_light_matrices((unsigned int *)p1);

    mesh = (short *)k_gtmenu_wheel_mesh_lods[model_idx];
    count = mesh[0];
    if (count != 0) {
        unsigned int *verts = (unsigned int *)((char *)mesh + 4);
        unsigned int code = 0x2d000000;
        unsigned int tag = 0x09000000;
        unsigned int *ot = ctx->ot;
        unsigned short shift = ctx->pos_shift;
        register int flip __asm__("$17") = ctx->flip;
        unsigned int *pkt = g_gtmenu_pkt_ptr;
        register unsigned int w0 __asm__("$16") = *verts;
        unsigned int w1 = verts[1];
        unsigned int w2 = verts[2];
        unsigned int w3 = verts[3];
        unsigned int w4 = verts[4];
        unsigned int w5 = verts[5];

        do {
            register unsigned int v3z __asm__("$4");
            register int flag1 __asm__("$10");
            int flag2;
            int sz1, sz2, sz3, sz4;
            int opz1, opz2;
            register unsigned short clut __asm__("$3");
            register unsigned short tpage __asm__("$2");

            GTE_MTC2_6(w2, w3, w4, w5, w0, w1);
            SWL_OFF(w1, pkt, 13);
            SWL_OFF(w3, pkt, 21);
            GTE_RTPT();

            w0 = verts[8];
            w1 = verts[9];
            w2 = verts[10];
            w3 = verts[11];
            v3z = verts[7];
            __asm__ volatile ("cfc2 %0, $31" : "=r"(flag1));
            GTE_SWC2(12, pkt[4]);
            GTE_MFC2(17, sz1);
            GTE_MFC2(18, sz2);
            GTE_MFC2(19, sz3);
            SWL_OFF(w5, pkt, 37);
            SWL_OFF(v3z, pkt, 29);
            GTE_NCLIP();

            sz1 += sz2;
            sz1 += sz3;
            __asm__ volatile (
                ".set noreorder\n\t"
                "lwc2 $0, %1\n\t"
                "mtc2 %2, $1\n\t"
                "mfc2 %0, $24\n\t"
                ".set reorder"
                : "=r"(opz1) : "m"(verts[6]), "r"(v3z));
            clut = ctx->clut;
            tpage = ctx->tpage;
            GTE_RTPS();

            w4 = verts[12];
            w5 = verts[13];
            pkt[1] = code;
            pkt[0] = tag;
            ((unsigned short *)pkt)[7] = clut;
            ((unsigned short *)pkt)[11] = tpage;
            if (flip == 0) {
                opz1 = -opz1;
            }
            __asm__ volatile ("cfc2 %0, $31" : "=r"(flag2));
            GTE_MFC2(19, sz4);
            {
                register int flg __asm__("$2") = flag1 | flag2;
                __asm__ volatile ("" : "=r"(flg) : "0"(flg));
                count--;
                GTE_NCLIP();

                sz1 += sz4;
                if (flg >= 0) {
                    unsigned int *ot_e;
                    int vis;
                    sz1 = (sz1 << shift) >> 15;
                    if (sz1 >= 4096) {
                        sz1 = 4095;
                    }
                    ot_e = &ot[sz1];
                    GTE_MFC2(24, opz2);
                    GTE_SWC2(12, pkt[8]);
                    if (flip != 0) {
                        opz2 = -opz2;
                    }
                    vis = opz1 & opz2;
                    __asm__ volatile ("");
                    GTE_SWC2(13, pkt[2]);
                    if (vis >= 0) {
                        GTE_SWC2(14, pkt[6]);
                        ADD_PRIM(ot_e, pkt);
                        pkt += 10;
                    }
                }
            }
            verts += 8;
        } while (count != 0);
        g_gtmenu_pkt_ptr = pkt;
    }
}
