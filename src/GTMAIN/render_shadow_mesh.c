#include <sys/types.h>
#include <libgte.h>
#include "gt_render.h"
extern unsigned int *g_gtmain_prim_alloc_ptr;
void gtmain_matrix_transpose(short *, short *);
void gtmain_matrix_mul(short *, short *, short *);
void gte_load_matrix_neg_y(short *);
void gtmain_matrix_scale(short *, short *, int);
void gtmain_matrix_shift_right(short *, short *, int);
void gtmain_set_mv_matrix_neg_y(int, int);
void gte_load_frustum_matrices(void *);
int frustum_cull_points(void *, SVECTOR *, int);
void rotate_vector_short(SVECTOR *, short *, SVECTOR *);
void clip_poly_flat(void *);
typedef struct {
    unsigned short num_tris;
    unsigned short num_quads;
    unsigned short shift;
    unsigned short after_shift_padding;
    SVECTOR bbox_min;
    SVECTOR bbox_max;
    unsigned int *verts;
} ShadowMesh;
typedef struct {
    SVECTOR pos;
    short sx, sy;
    int pad[5];
} ClipVert;
typedef struct {
    int pos[3];
    int pad[2];
    short mat[10];
} ObjXform;
typedef struct {
    short camera_ptr_lo;
    short camera_ptr_hi;
    short scr_w;        /* 4 */
    short scr_h;        /* 6 */
    unsigned short near_z; /* 8 */
    short after_near_z_padding[15];
    unsigned short pos_shift; /* 40 */
    short mat_shift;    /* 42 */
    int cam_pos[3];     /* 44, 48, 52 */
    SVECTOR obj_cam;    /* 56 */
    short cam_mat[10];  /* 64 */
    int cam_trans[3];   /* 84, 88, 92 */
    short mv_mat[10];   /* 96 */
    int after_mv_mat_padding[10];
    unsigned int clip_rgb; /* 156 */
    int after_clip_rgb_padding[2];
    void *clip_ot;      /* 168 */
    void *clip_pkt;     /* 172 */
    int after_clip_pkt_padding;
    void *clip_pkt_out; /* 180 */
    union {
        SVECTOR bbox[8];
        short clip_nverts;
    } u184;             /* 184..247 */
    short inv_mat[10];  /* 248 */
    int rel_pos[3];     /* 268, 272, 276 */
    SVECTOR rel_svec;   /* 280 */
    int after_rel_svec_padding[9];
    ClipVert clip_v[4]; /* 324, 356, 388, 420 */
    int after_clip_verts_padding[103];
    ObjXform obj_xf;    /* 864..903 */
    int after_obj_xf_padding[6];
    unsigned int *ot;   /* 928 */
    unsigned int *pkt;  /* 932 */
} RenderCtx;
static inline int clip_backface_test(RenderCtx *ctx)
{
    register int cx __asm__("$5") = ctx->obj_cam.vx;
    register int cy __asm__("$6") = ctx->obj_cam.vy;
    register int cz __asm__("$7") = ctx->obj_cam.vz;
    register int m1 __asm__("$5");
    register int m2 __asm__("$6");
    register int m3 __asm__("$7");
    register int r0 __asm__("$3");
    register int r1 __asm__("$4");
    register int r2 __asm__("$2");
    register int n1 __asm__("$3");
    register int n2 __asm__("$2");
    register int n3 __asm__("$4");

    __asm__ ("" : "=r"(cx), "=r"(cy), "=r"(cz) : "0"(cx), "1"(cy), "2"(cz));
    {
        register int a0 __asm__("$2") = ctx->clip_v[1].pos.vx;
        register int a1 __asm__("$3") = ctx->clip_v[1].pos.vy;
        register int a2 __asm__("$2");
        register int b0 __asm__("$3");
        register int b1 __asm__("$4");
        register int b2 __asm__("$2");
        a0 -= cx;
        __asm__ volatile ("ctc2 %0, $0" : : "r"(a0));
        a1 -= cy;
        a2 = ctx->clip_v[1].pos.vz;
        __asm__ volatile ("ctc2 %0, $2" : : "r"(a1));
        b0 = ctx->clip_v[2].pos.vx;
        a2 -= cz;
        __asm__ volatile ("ctc2 %0, $4" : : "r"(a2));
        b0 -= cx;
        b1 = ctx->clip_v[2].pos.vy;
        __asm__ volatile ("mtc2 %0, $9" : : "r"(b0));
        b2 = ctx->clip_v[2].pos.vz;
        b1 -= cy;
        __asm__ volatile ("mtc2 %0, $10" : : "r"(b1));
        b2 -= cz;
        __asm__ volatile ("mtc2 %0, $11" : : "r"(b2));
    }

    {
        register int c0 __asm__("$3") = ctx->clip_v[0].pos.vx;
        register int c1 __asm__("$4") = ctx->clip_v[0].pos.vy;
        register int c2 __asm__("$2");
        __asm__ volatile ("nop; nop; c2 0x170000c");
        c2 = ctx->clip_v[0].pos.vz;
        c0 -= cx;
        c1 -= cy;
        c2 -= cz;
        __asm__ volatile (
            ".set noreorder\n\t"
            "mfc2 %0, $25\n\t"
            "mfc2 %1, $26\n\t"
            "mfc2 %2, $27\n\t"
            ".set reorder"
            : "=r"(m1), "=r"(m2), "=r"(m3));
        __asm__ volatile (
            ".set noreorder\n\t"
            "mtc2 %0, $9\n\t"
            "mtc2 %1, $10\n\t"
            "mtc2 %2, $11\n\t"
            ".set reorder"
            : : "r"(c0), "r"(c1), "r"(c2));
    }

    __asm__ volatile ("ctc2 %0, $16" : : "r"((m1 & 0xfff) | ((m2 & 0xfff) << 16)));
    m1 >>= 12;
    m2 >>= 12;
    __asm__ volatile ("ctc2 %0, $17" : : "r"((m3 & 0xfff) | ((m1 & 0xfff) << 16)));
    m3 >>= 12;
    m1 >>= 12;
    __asm__ volatile ("ctc2 %0, $18" : : "r"((m2 & 0xfff) | ((m3 & 0xfff) << 16)));
    m2 >>= 12;
    m3 >>= 12;
    {
        register int lo __asm__("$2") = m1 & 0xffff;
        register int hi __asm__("$3") = m2 << 16;
        __asm__ volatile ("ctc2 %0, $19" : : "r"(lo | hi));
    }
    __asm__ volatile ("ctc2 %0, $20" : : "r"(m3));

    r0 = *(int *)&ctx->mv_mat[0];
    r1 = *(int *)&ctx->mv_mat[4];
    __asm__ volatile ("nop; nop; c2 0x45e012");
    r2 = *(int *)&ctx->mv_mat[8];
    __asm__ volatile (
        ".set noreorder\n\t"
        "ctc2 %3, $0\n\t"
        "ctc2 %4, $2\n\t"
        "ctc2 %5, $4\n\t"
        "mfc2 %0, $25\n\t"
        "mfc2 %1, $26\n\t"
        "mfc2 %2, $27\n\t"
        ".set reorder"
        : "=r"(n1), "=r"(n2), "=r"(n3)
        : "r"(r0), "r"(r1), "r"(r2));
    n1 >>= 12;
    n2 += n1;
    n2 >>= 12;
    return n3 + n2;
}

void render_shadow_mesh(RenderCtx *ctx, ShadowMesh *mesh_arg)
{
    int scale = 0x10000;
    register int exp __asm__("$8") = 16;
    RenderCtx *p1 = ctx;
    RenderCtx *p2 = ctx;
    ObjXform *xf = &ctx->obj_xf;
    register int dx __asm__("$7");
    register int dy __asm__("$4");
    register int dz __asm__("$6");
    register ShadowMesh *mesh_in __asm__("$5") = mesh_arg;
    register ShadowMesh *mesh __asm__("$23");
    register int ax __asm__("$3");
    register int ay __asm__("$2");
    register int az __asm__("$2");
    int lzc, bits, s;
    short *cam_mat;
    short *mv_mat;
    short *obj_mat;
    int clip;

    {
        register int lx0 __asm__("$3") = xf->pos[0];
        register int cx0 __asm__("$2") = ctx->cam_pos[0];
        dy = xf->pos[1];
        dz = xf->pos[2];
        dx = lx0 - cx0;
        {
            register int cy0 __asm__("$2") = ctx->cam_pos[1];
            register int cz0 __asm__("$3") = ctx->cam_pos[2];
            __asm__ volatile ("" : "=r"(dx), "=r"(cy0), "=r"(cz0) : "0"(dx), "1"(cy0), "2"(cz0));
            mesh = mesh_in;
            ctx->rel_pos[0] = dx;
            __asm__ volatile ("" : "=r"(mesh) : "0"(mesh) : "memory");
            dy -= cy0;
            dz -= cz0;
        }
    }
    ax = dx;
    ctx->rel_pos[1] = dy;
    ctx->rel_pos[2] = dz;
    if (dx < 0) ax = -dx;
    ay = dy;
    if (dy < 0) ay = -dy;
    ax |= ay;
    az = dz;
    if (dz < 0) az = -dz;
    ax |= az;
    __asm__ volatile (
        "mtc2 %1, $30\n\t"
        "nop\n\t"
        "nop\n\t"
        "mfc2 %0, $31"
        : "=r"(lzc) : "r"(ax));

    s = mesh->shift;
    bits = 31 - lzc;
    s = s + exp - 16;
    if (bits < s) {
        bits = s;
    }
    s = bits - s;
    bits -= 12;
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
        register int neg __asm__("$2") = -exp;
        scale <<= neg;
    }

    cam_mat = p1->cam_mat;
    gte_load_matrix_neg_y(cam_mat);
    __asm__ volatile (
        "lwc2 $0, 280(%0)\n\t"
        "lwc2 $1, 284(%0)\n\t"
        "nop\n\t"
        "nop\n\t"
        "c2 0x486012"
        : : "r"(p2));
    __asm__ volatile (
        "swc2 $9, 84(%0)\n\t"
        "swc2 $10, 88(%0)\n\t"
        "swc2 $11, 92(%0)"
        : : "r"(p1) : "memory");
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
    obj_mat = xf->mat;
    gtmain_matrix_mul(mv_mat, cam_mat, obj_mat);
    gtmain_matrix_scale(mv_mat, mv_mat, (short)scale);
    gtmain_matrix_shift_right(mv_mat, mv_mat, s);
    gtmain_set_mv_matrix_neg_y((int)p1, (int)mv_mat);
    gte_load_frustum_matrices(p1);

    {
        register RenderCtx *ca0 __asm__("$4") = p1;
        register SVECTOR *ca1 __asm__("$5") = p2->u184.bbox;
        register int ca2 __asm__("$6") = 8;
        register int xy0 __asm__("$2");
        register int xy1 __asm__("$3");
        register int z0 __asm__("$7");
        register int z1 __asm__("$10");
        register int x0 __asm__("$8");
        register int x1 __asm__("$9");
        int y0, y1;
        SVECTOR *b = p2->u184.bbox;
        __asm__ ("" : "=r"(ca0), "=r"(ca1), "=r"(ca2) : "0"(ca0), "1"(ca1), "2"(ca2));
        xy0 = *(int *)&mesh->bbox_min;
        xy1 = *(int *)&mesh->bbox_max;
        z0 = mesh->bbox_min.vz;
        z1 = mesh->bbox_max.vz;
        __asm__ ("" : "=r"(xy0), "=r"(xy1), "=r"(z0), "=r"(z1) : "0"(xy0), "1"(xy1), "2"(z0), "3"(z1));
        x0 = (xy0 << 16) >> 16;
        x1 = (xy1 << 16) >> 16;
        __asm__ ("" : "=r"(x0), "=r"(x1) : "0"(x0), "1"(x1));
        y0 = xy0 >> 16;
        y1 = xy1 >> 16;
        b[0].vx = x0; b[0].vy = y0; b[0].vz = z0;
        b[1].vx = x1; b[1].vy = y0; b[1].vz = z0;
        b[2].vx = x0; b[2].vy = y1; b[2].vz = z0;
        b[3].vx = x1; b[3].vy = y1; b[3].vz = z0;
        b[4].vx = x0; b[4].vy = y0; b[4].vz = z1;
        b[5].vx = x1; b[5].vy = y0; b[5].vz = z1;
        b[6].vx = x0; b[6].vy = y1; b[6].vz = z1;
        b[7].vx = x1; b[7].vy = y1; b[7].vz = z1;
        clip = frustum_cull_points(ca0, ca1, ca2);
    }

    if ((clip & 0x1f) == 0) {
        short *inv = p2->inv_mat;
        register unsigned int *verts __asm__("$4");
        gtmain_matrix_transpose(inv, obj_mat);
        gtmain_matrix_scale(inv, inv, (short)-scale);
        rotate_vector_short(&p1->obj_cam, inv, &p2->rel_svec);
        {
            unsigned int t0, t1;
            __asm__ volatile (
                "lw %1, 96(%2)\n\t"
                "lw %0, 100(%2)\n\t"
                "ctc2 %1, $0\n\t"
                "lw %1, 104(%2)\n\t"
                "ctc2 %0, $1\n\t"
                "lw %0, 108(%2)\n\t"
                "ctc2 %1, $2\n\t"
                "lw %1, 112(%2)\n\t"
                "ctc2 %0, $3\n\t"
                "ctc2 %1, $4"
                : "=&r"(t0), "=&r"(t1)
                : "r"(p1));
        }

        verts = mesh->verts;
        ctx->pkt = g_gtmain_prim_alloc_ptr;
        if (((clip >> 16) & 0x3f) == 0) {
            int count = mesh->num_tris;
            unsigned int *pkt = ctx->pkt;
            register unsigned int *v __asm__("$5") = verts;
            __asm__ ("" : "=r"(pkt) : "0"(pkt));
            if (count != 0) {
                unsigned int w0, w1, w2, w3, w4, w5;
                unsigned int *ot;
                int shift;
                __asm__ ("" : "=r"(count), "=r"(v) : "0"(count), "1"(v));
                w0 = v[0]; w1 = v[1]; w2 = v[2]; w3 = v[3]; w4 = v[4]; w5 = v[5];
                ot = ctx->ot;
                shift = ctx->pos_shift;
                while (count != 0) {
                    int opz, sz1, sz2, sz3, cmp;
                    unsigned int *ot_e;
                    GTE_MTC2_6(w4, w5, w2, w3, w0, w1);
                    count--;
                    pkt[0] = 0x04000000;
                    __asm__ volatile ("nop; nop; c2 0x280030");
                    w0 = v[6]; w1 = v[7]; w2 = v[8]; w3 = v[9];
                    __asm__ volatile ("nop; nop; c2 0x1400006");
                    w4 = v[10]; w5 = v[11];
                    __asm__ volatile ("mfc2 %0, $24" : "=r"(opz));
                    __asm__ volatile ("mfc2 %0, $17" : "=r"(sz1));
                    pkt[1] = 0x20000000;
                    if (opz >= 0) {
                        __asm__ volatile ("mfc2 %0, $18" : "=r"(sz2));
                        __asm__ volatile ("mfc2 %0, $19" : "=r"(sz3));
                        cmp = sz1 < sz2;
                        GTE_SWC2(12, pkt[4]);
                        if (cmp) sz1 = sz2;
                        __asm__ volatile ("");
                        cmp = sz1 < sz3;
                        GTE_SWC2(13, pkt[3]);
                        if (cmp) sz1 = sz3;
                        GTE_SWC2(14, pkt[2]);
                        sz1 = (sz1 << shift) >> 13;
                        if (sz1 >= 4096) sz1 = 4095;
                        ot_e = &ot[sz1];
                        ADD_PRIM(ot_e, pkt);
                        pkt += 5;
                    }
                    v += 6;
                }
                ctx->pkt = pkt;
                verts = v;
            }
            {
                register int nquads __asm__("$5") = mesh->num_quads;
                register unsigned int *qv __asm__("$7") = verts;
                register unsigned int *qpkt __asm__("$8") = ctx->pkt;
                if (nquads != 0) {
                    unsigned int w0, w1, w2, w3, w4, w5;
                    __asm__ ("" : "=r"(nquads), "=r"(qv) : "0"(nquads), "1"(qv));
                    w0 = qv[0]; w1 = qv[1]; w2 = qv[2]; w3 = qv[3]; w4 = qv[4]; w5 = qv[5];
                    if (nquads != 0) {
                        register unsigned int qtag __asm__("$19") = 0x05000000;
                        register unsigned int qcol __asm__("$17") = 0x28000000;
                        __asm__ ("" : "=r"(qtag), "=r"(qcol) : "0"(qtag), "1"(qcol));
                        do {
                            register int sz1 __asm__("$2");
                            register int cmp __asm__("$3");
                            register int opz1 __asm__("$9");
                            int sz2, sz3, opz2;
                            register int sz4 __asm__("$4");
                            register unsigned int *ot __asm__("$10");
                            register unsigned int *ot_e __asm__("$4");
                            register int shift __asm__("$6");
                            GTE_MTC2_6(w2, w3, w4, w5, w0, w1);
                            nquads--;
                            qpkt[0] = qtag;
                            __asm__ volatile ("nop; nop; c2 0x280030");
                            w0 = qv[8]; w1 = qv[9]; w2 = qv[10]; w3 = qv[11];
                            __asm__ volatile ("nop; nop; c2 0x1400006");
                            __asm__ volatile (
                                ".set noreorder\n\t"
                                "lwc2 $0, %1\n\t"
                                "lwc2 $1, %2\n\t"
                                "mfc2 %0, $24\n\t"
                                ".set reorder"
                                : "=r"(opz1) : "m"(qv[6]), "m"(qv[7]));
                            GTE_SWC2(12, qpkt[3]);
                            __asm__ volatile ("mfc2 %0, $17" : "=r"(sz1));
                            __asm__ volatile ("mfc2 %0, $18" : "=r"(sz2));
                            __asm__ volatile ("mfc2 %0, $19" : "=r"(sz3));
                            ot = ctx->ot;
                            __asm__ ("" : "=r"(ot) : "0"(ot));
                            cmp = sz1 < sz2;
                            __asm__ volatile ("nop; nop; c2 0x180001");
                            opz1 = -opz1;
                            if (cmp) sz1 = sz2;
                            qpkt[1] = qcol;
                            cmp = sz1 < sz3;
                            if (cmp) sz1 = sz3;
                            w4 = qv[12]; w5 = qv[13];
                            __asm__ volatile ("mfc2 %0, $19" : "=r"(sz4));
                            shift = ctx->pos_shift;
                            __asm__ ("" : "=r"(shift) : "0"(shift));
                            cmp = sz1 < sz4;
                            __asm__ volatile ("nop; nop; c2 0x1400006");
                            if (cmp) sz1 = sz4;
                            sz1 = (sz1 << shift) >> 13;
                            cmp = sz1 < 4096;
                            if (!cmp) sz1 = 4095;
                            ot_e = &ot[sz1];
                            __asm__ volatile ("mfc2 %0, $24" : "=r"(opz2));
                            GTE_SWC2(12, qpkt[5]);
                            {
                                register int opz __asm__("$2") = opz1 & opz2;
                                __asm__ volatile ("");
                                GTE_SWC2(13, qpkt[2]);
                                if (opz >= 0) {
                                    GTE_SWC2(14, qpkt[4]);
                                    ADD_PRIM(ot_e, qpkt);
                                    qpkt += 6;
                                }
                            }
                            qv += 8;
                        } while (nquads != 0);
                    }
                    ctx->pkt = qpkt;
                }
            }
        } else {
            int count = mesh->num_tris;
            register unsigned int *v __asm__("$16") = verts;
            unsigned int *pkt = ctx->pkt;
            if (count != 0) {
                unsigned int w0, w1, w2, w3, w4, w5;
                int shift;
                __asm__ ("" : "=r"(v) : "0"(v));
                w0 = v[0]; w1 = v[1]; w2 = v[2]; w3 = v[3]; w4 = v[4]; w5 = v[5];
                shift = ctx->pos_shift;
                __asm__ ("" : "=r"(count) : "0"(count));
                if (count != 0) {
                    unsigned int col = 0x20000000;
                    __asm__ ("" : "=r"(col) : "0"(col));
                    do {
                        int flg, sz1, cmp, opz, sz2, sz3;
                        unsigned int *ot, *ot_e;
                        int near_z;
                        GTE_MTC2_6(w4, w5, w2, w3, w0, w1);
                        pkt[0] = 0x04000000;
                        __asm__ volatile ("nop; nop; c2 0x280030");
                        count--;
                        w0 = v[6]; w1 = v[7]; w2 = v[8]; w3 = v[9];
                        __asm__ volatile ("cfc2 %0, $31" : "=r"(flg));
                        __asm__ volatile ("mfc2 %0, $17" : "=r"(sz1));
                        ot = ctx->ot;
                        near_z = ctx->near_z;
                        __asm__ volatile ("nop; nop; c2 0x1400006");
                        w4 = v[10]; w5 = v[11];
                        __asm__ volatile ("mfc2 %0, $24" : "=r"(opz));
                        __asm__ volatile ("mfc2 %0, $18" : "=r"(sz2));
                        __asm__ volatile ("mfc2 %0, $19" : "=r"(sz3));
                        cmp = sz1 < sz2;
                        GTE_SWC2(12, pkt[4]);
                        if (cmp) sz1 = sz2;
                        __asm__ volatile ("");
                        cmp = sz1 < sz3;
                        GTE_SWC2(13, pkt[3]);
                        if (cmp) sz1 = sz3;
                        __asm__ volatile ("");
                        cmp = sz1 < near_z;
                        if (!cmp) {
                            sz1 = (sz1 << shift) >> 13;
                            cmp = sz1 < 4096;
                            if (!cmp) sz1 = 4095;
                            ot_e = &ot[sz1];
                            if (flg < 0) {
                                __asm__ volatile (
                                    "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                    "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                    "swc2 $4, %4\n\tswc2 $5, %5"
                                    : "=m"(*(int *)&ctx->clip_v[2].pos.vx), "=m"(*(int *)&ctx->clip_v[2].pos.vz),
                                      "=m"(*(int *)&ctx->clip_v[1].pos.vx), "=m"(*(int *)&ctx->clip_v[1].pos.vz),
                                      "=m"(*(int *)&ctx->clip_v[0].pos.vx), "=m"(*(int *)&ctx->clip_v[0].pos.vz));
                                opz = clip_backface_test(ctx);
                            }
                            GTE_SWC2(14, pkt[2]);
                            if (opz >= 0) {
                                register int minv __asm__("$2");
                                register int x1 __asm__("$3");
                                register int c1 __asm__("$4");
                                register int c2 __asm__("$5");
                                register int x2 __asm__("$6");
                                register int maxv __asm__("$7");
                                int lim, span, cap;
                                GTE_SWC2(12, *(int *)&ctx->clip_v[2].sx);
                                GTE_SWC2(13, *(int *)&ctx->clip_v[1].sx);
                                GTE_SWC2(14, *(int *)&ctx->clip_v[0].sx);
                                minv = ctx->clip_v[0].sx;
                                x1 = ctx->clip_v[1].sx;
                                x2 = ctx->clip_v[2].sx;
                                maxv = minv;
                                c1 = x1 < minv;
                                c2 = minv < x1;
                                if (c1) minv = x1;
                                if (c2) maxv = x1;
                                c1 = x2 < minv;
                                c2 = maxv < x2;
                                if (c1) minv = x2;
                                cap = 1023;
                                if (c2) maxv = x2;
                                lim = ctx->scr_w;
                                span = maxv - minv;
                                if (maxv > 0 && minv < lim) {
                                    register int d __asm__("$2") = cap - span;
                                    flg |= d;
                                    minv = ctx->clip_v[0].sy;
                                    x1 = ctx->clip_v[1].sy;
                                    x2 = ctx->clip_v[2].sy;
                                    maxv = minv;
                                    c1 = x1 < minv;
                                    c2 = minv < x1;
                                    if (c1) minv = x1;
                                    if (c2) maxv = x1;
                                    c1 = x2 < minv;
                                    c2 = maxv < x2;
                                    if (c1) minv = x2;
                                    cap = 511;
                                    if (c2) maxv = x2;
                                    lim = ctx->scr_h;
                                    span = maxv - minv;
                                    if (maxv > 0 && minv < lim) {
                                        register int d2 __asm__("$2") = cap - span;
                                        flg |= d2;
                                        pkt[1] = col;
                                        if (flg < 0) {
                                            __asm__ volatile (
                                                "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                                "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                                "swc2 $4, %4\n\tswc2 $5, %5"
                                                : "=m"(*(int *)&ctx->clip_v[2].pos.vx), "=m"(*(int *)&ctx->clip_v[2].pos.vz),
                                                  "=m"(*(int *)&ctx->clip_v[1].pos.vx), "=m"(*(int *)&ctx->clip_v[1].pos.vz),
                                                  "=m"(*(int *)&ctx->clip_v[0].pos.vx), "=m"(*(int *)&ctx->clip_v[0].pos.vz));
                                            ctx->clip_ot = ot_e;
                                            ctx->clip_pkt = pkt;
                                            ctx->u184.clip_nverts = 3;
                                            ctx->clip_rgb = col;
                                            clip_poly_flat(ctx);
                                            pkt = ctx->clip_pkt_out;
                                            w0 = v[6]; w1 = v[7]; w2 = v[8]; w3 = v[9]; w4 = v[10]; w5 = v[11];
                                        } else {
                                            ADD_PRIM(ot_e, pkt);
                                            pkt += 5;
                                        }
                                    }
                                }
                            }
                        }
                        v += 6;
                    } while (count != 0);
                }
                ctx->pkt = pkt;
                verts = v;
            }
            count = mesh->num_quads;
            pkt = ctx->pkt;
            {
                unsigned int *v = verts;
                if (count != 0) {
                    unsigned int w0 = v[0], w1 = v[1], w2 = v[2], w3 = v[3], w4 = v[4], w5 = v[5];
                    __asm__ ("" : "=r"(count) : "0"(count));
                    while (count != 0) {
                        int flg, rtps_flag, cmp, opz1, sz1, sz2, sz3, sz4, opz2;
                        unsigned int *ot, *ot_e;
                        int near_z, shift;
                        GTE_MTC2_6(w2, w3, w4, w5, w0, w1);
                        pkt[0] = 0x05000000;
                        __asm__ volatile ("nop; nop; c2 0x280030");
                        count--;
                        w0 = v[8]; w1 = v[9]; w2 = v[10]; w3 = v[11];
                        __asm__ volatile ("cfc2 %0, $31" : "=r"(flg));
                        GTE_SWC2(12, pkt[3]);
                        GTE_SWC2(12, *(int *)&ctx->clip_v[1].sx);
                        __asm__ volatile ("swc2 $0, %0\n\tswc2 $1, %1" : "=m"(*(int *)&ctx->clip_v[1].pos.vx), "=m"(*(int *)&ctx->clip_v[1].pos.vz));
                        ot = ctx->ot;
                        near_z = ctx->near_z;
                        __asm__ volatile ("nop; nop; c2 0x1400006");
                        __asm__ volatile (
                            ".set noreorder\n\t"
                            "lwc2 $0, %1\n\t"
                            "lwc2 $1, %2\n\t"
                            "mfc2 %0, $24\n\t"
                            ".set reorder"
                            : "=r"(opz1) : "m"(v[6]), "m"(v[7]));
                        __asm__ volatile ("mfc2 %0, $17" : "=r"(sz1));
                        __asm__ volatile ("mfc2 %0, $18" : "=r"(sz2));
                        __asm__ volatile ("mfc2 %0, $19" : "=r"(sz3));
                        __asm__ ("" : "=r"(sz2), "=r"(sz3) : "0"(sz2), "1"(sz3));
                        shift = ctx->pos_shift;
                        __asm__ ("" : "=r"(shift) : "0"(shift));
                        cmp = sz1 < sz2;
                        __asm__ volatile ("nop; nop; c2 0x180001");
                        pkt[1] = 0x28000000;
                        if (cmp) sz1 = sz2;
                        opz1 = -opz1;
                        cmp = sz1 < sz3;
                        if (cmp) sz1 = sz3;
                        w4 = v[12]; w5 = v[13];
                        __asm__ volatile ("cfc2 %0, $31" : "=r"(rtps_flag));
                        __asm__ volatile ("mfc2 %0, $19" : "=r"(sz4));
                        flg |= rtps_flag;
                        cmp = sz1 < sz4;
                        __asm__ volatile ("nop; nop; c2 0x1400006");
                        if (cmp) sz1 = sz4;
                        cmp = sz1 < near_z;
                        sz1 = (sz1 << shift) >> 13;
                        if (!cmp) {
                            cmp = sz1 < 4096;
                            if (!cmp) sz1 = 4095;
                            ot_e = &ot[sz1];
                            __asm__ volatile ("mfc2 %0, $24" : "=r"(opz2));
                            opz1 &= opz2;
                            if (flg < 0) {
                                __asm__ volatile (
                                    "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                    "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                    "swc2 $4, %4\n\tswc2 $5, %5"
                                    : "=m"(*(int *)&ctx->clip_v[3].pos.vx), "=m"(*(int *)&ctx->clip_v[3].pos.vz),
                                      "=m"(*(int *)&ctx->clip_v[2].pos.vx), "=m"(*(int *)&ctx->clip_v[2].pos.vz),
                                      "=m"(*(int *)&ctx->clip_v[0].pos.vx), "=m"(*(int *)&ctx->clip_v[0].pos.vz));
                                opz1 = clip_backface_test(ctx);
                            }
                            GTE_SWC2(12, *(int *)&ctx->clip_v[2].sx);
                            if (opz1 >= 0) {
                                register int minv __asm__("$2");
                                register int x1 __asm__("$3");
                                register int c1 __asm__("$4");
                                register int x2 __asm__("$5");
                                register int maxv __asm__("$6");
                                register int c2 __asm__("$7");
                                int lim, span, cap;
                                GTE_SWC2(13, *(int *)&ctx->clip_v[0].sx);
                                GTE_SWC2(14, *(int *)&ctx->clip_v[3].sx);
                                minv = ctx->clip_v[0].sx;
                                x1 = ctx->clip_v[1].sx;
                                maxv = minv;
                                c1 = x1 < minv;
                                c2 = minv < x1;
                                if (c1) minv = x1;
                                x2 = ctx->clip_v[2].sx;
                                if (c2) maxv = x1;
                                c1 = x2 < minv;
                                c2 = maxv < x2;
                                if (c1) minv = x2;
                                x1 = ctx->clip_v[3].sx;
                                if (c2) maxv = x2;
                                c1 = x1 < minv;
                                c2 = maxv < x1;
                                if (c1) minv = x1;
                                if (c2) maxv = x1;
                                cap = 1023;
                                lim = ctx->scr_w;
                                span = maxv - minv;
                                if (maxv > 0 && minv < lim) {
                                    register int d __asm__("$2") = cap - span;
                                    flg |= d;
                                    minv = ctx->clip_v[0].sy;
                                    x1 = ctx->clip_v[1].sy;
                                    maxv = minv;
                                    c1 = x1 < minv;
                                    c2 = minv < x1;
                                    if (c1) minv = x1;
                                    x2 = ctx->clip_v[2].sy;
                                    if (c2) maxv = x1;
                                    c1 = x2 < minv;
                                    c2 = maxv < x2;
                                    if (c1) minv = x2;
                                    x1 = ctx->clip_v[3].sy;
                                    if (c2) maxv = x2;
                                    c1 = x1 < minv;
                                    c2 = maxv < x1;
                                    if (c1) minv = x1;
                                    if (c2) maxv = x1;
                                    cap = 511;
                                    lim = ctx->scr_h;
                                    span = maxv - minv;
                                    if (maxv > 0 && minv < lim) {
                                        register int d2 __asm__("$2") = cap - span;
                                        flg |= d2;
                                        if (flg < 0) {
                                            __asm__ volatile (
                                                "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                                "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                                "swc2 $4, %4\n\tswc2 $5, %5"
                                                : "=m"(*(int *)&ctx->clip_v[3].pos.vx), "=m"(*(int *)&ctx->clip_v[3].pos.vz),
                                                  "=m"(*(int *)&ctx->clip_v[2].pos.vx), "=m"(*(int *)&ctx->clip_v[2].pos.vz),
                                                  "=m"(*(int *)&ctx->clip_v[0].pos.vx), "=m"(*(int *)&ctx->clip_v[0].pos.vz));
                                            ctx->u184.clip_nverts = 4;
                                            ctx->clip_ot = ot_e;
                                            ctx->clip_pkt = pkt;
                                            ctx->clip_rgb = 0x28000000;
                                            clip_poly_flat(ctx);
                                            pkt = ctx->clip_pkt_out;
                                            w0 = v[8]; w1 = v[9]; w2 = v[10]; w3 = v[11]; w4 = v[12]; w5 = v[13];
                                        } else {
                                            ADD_PRIM(ot_e, pkt);
                                            GTE_SWC2(12, pkt[5]);
                                            GTE_SWC2(13, pkt[2]);
                                            GTE_SWC2(14, pkt[4]);
                                            pkt += 6;
                                        }
                                    }
                                }
                            }
                        }
                        v += 8;
                    }
                    ctx->pkt = pkt;
                }
            }
        }
        g_gtmain_prim_alloc_ptr = ctx->pkt;
    }
}
asm("\t.globl\tcar_shadow_render\ncar_shadow_render = render_shadow_mesh\n");
