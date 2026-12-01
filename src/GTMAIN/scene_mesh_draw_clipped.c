#include <sys/types.h>
#include <libgte.h>
#include "gt_render.h"
#include "gt_mesh_render.h"

void clip_poly_flat(void *);
void clip_poly_g(void *);
void clip_poly_gt(void *);

typedef struct {
    unsigned int *verts;     /* 0 */
    unsigned int *polys;     /* 4 */
    int after_polys_padding[10];           /* 8..47 */
    unsigned short n_f3;     /* 48 */
    unsigned short n_f4;     /* 50 */
    unsigned short n_g3;     /* 52 */
    unsigned short n_g4;     /* 54 */
    unsigned short n_ft3;    /* 56 */
    unsigned short n_ft4;    /* 58 */
    unsigned short n_gt3;    /* 60 */
    unsigned short n_gt4;    /* 62 */
} CourseMesh;

typedef struct {
    SVECTOR pos;      /* 0..7 */
    short sx, sy;     /* 8..11 */
    short u, v;       /* 12..15 */
    unsigned int rgb; /* 16..19 */
    int pad[3];       /* 20..31 */
} ClipVert;

typedef struct {
    short flags;        /* 0 */
    unsigned char u, v; /* 2, 3 */
    SVECTOR pos;        /* 4..11 */
    short sx, sy;       /* 12..15 */
} SubdivVert;

typedef struct {
    short camera_ptr_lo;
    short camera_ptr_hi;
    short scr_w;              /* 4 */
    short scr_h;              /* 6 */
    unsigned short near_z;    /* 8 */
    short pad0a[15];
    unsigned short pos_shift; /* 40 */
    short mat_shift;          /* 42 */
    int cam_pos[3];           /* 44, 48, 52 */
    SVECTOR obj_cam;          /* 56 */
    short cam_mat[10];        /* 64 */
    int cam_trans[3];         /* 84, 88, 92 */
    short mv_mat[10];         /* 96 */
    int after_mv_mat_padding[10];
    unsigned int clip_rgb;    /* 156 */
    unsigned int subdiv_rgb;  /* 160 */
    unsigned int clip_tex;    /* 164 */
    void *clip_ot;            /* 168 */
    void *clip_pkt;           /* 172 */
    void *subdiv_last;        /* 176 */
    void *clip_pkt_out;       /* 180 */
    union {
        short clip_nverts;
        int subdiv_thresh;
    } u184;
    unsigned short subdiv_max_depth; /* 188 */
    short padbe[3];           /* 190..195 */
    signed char subdiv_idx[8];/* 196..203 */
    SubdivVert *subdiv_stk[25]; /* 204..303 */
    SubdivVert subdiv_v[38];  /* 304..911 (clip_v[4] overlays +20 at 324..451) */
    CourseMesh *mesh;         /* 912 */
    unsigned char *verts;     /* 916 */
    unsigned short *fog_lut;  /* 920 */
    unsigned int *ot;         /* 924 */
    unsigned int *pkt;        /* 928 */
    unsigned char *poly_ptr;  /* 932 */
    unsigned char *save_v0;   /* 936 */
    unsigned char *save_v1;   /* 940 */
    unsigned char *save_v2;   /* 944 */
    int unused_before_save_hdr;               /* 948 */
    unsigned int save_hdr;    /* 952 */
    int pad3bc;               /* 956 */
    int save_count;           /* 960 */
} CourseRenderCtx;

#define COURSE_CLIP_V(c) ((ClipVert *)((char *)(c)->subdiv_v + 20))

#define COURSE_CLIP_BACKFACE_TEST(ctx, va, vb, vc, out) do { \
    register int cx __asm__("$5"); \
    register int cy __asm__("$6"); \
    register int cz __asm__("$7"); \
    register int m1 __asm__("$5"); \
    register int m2 __asm__("$6"); \
    register int m3 __asm__("$7"); \
    register int r0 __asm__("$3"); \
    register int r1 __asm__("$4"); \
    register int r2 __asm__("$2"); \
    register int n1 __asm__("$3"); \
    register int n2 __asm__("$2"); \
    register int n3 __asm__("$4"); \
    cx = (ctx)->obj_cam.vx; \
    cy = (ctx)->obj_cam.vy; \
    cz = (ctx)->obj_cam.vz; \
    __asm__ ("" : "=r"(cx), "=r"(cy), "=r"(cz) : "0"(cx), "1"(cy), "2"(cz)); \
    { \
        register int a0 __asm__("$2"); \
        register int a1 __asm__("$3"); \
        register int a2 __asm__("$2"); \
        register int b0 __asm__("$3"); \
        register int b1 __asm__("$4"); \
        register int b2 __asm__("$2"); \
        a0 = (va)->vx; \
        a1 = (va)->vy; \
        a0 -= cx; \
        __asm__ volatile ("ctc2 %0, $0" : : "r"(a0)); \
        a1 -= cy; \
        a2 = (va)->vz; \
        __asm__ volatile ("ctc2 %0, $2" : : "r"(a1)); \
        b0 = (vc)->vx; \
        a2 -= cz; \
        __asm__ volatile ("ctc2 %0, $4" : : "r"(a2)); \
        b0 -= cx; \
        b1 = (vc)->vy; \
        __asm__ volatile ("mtc2 %0, $9" : : "r"(b0)); \
        b2 = (vc)->vz; \
        b1 -= cy; \
        __asm__ volatile ("mtc2 %0, $10" : : "r"(b1)); \
        b2 -= cz; \
        __asm__ volatile ("mtc2 %0, $11" : : "r"(b2)); \
    } \
    { \
        register int c0 __asm__("$3"); \
        register int c1 __asm__("$4"); \
        register int c2 __asm__("$2"); \
        c0 = (vb)->vx; \
        c1 = (vb)->vy; \
        __asm__ volatile ("nop; nop; c2 0x170000c"); \
        c2 = (vb)->vz; \
        c0 -= cx; \
        c1 -= cy; \
        c2 -= cz; \
        __asm__ volatile ( \
            ".set noreorder\n\t" \
            "mfc2 %0, $25\n\t" \
            "mfc2 %1, $26\n\t" \
            "mfc2 %2, $27\n\t" \
            ".set reorder" \
            : "=r"(m1), "=r"(m2), "=r"(m3)); \
        __asm__ volatile ( \
            ".set noreorder\n\t" \
            "mtc2 %0, $9\n\t" \
            "mtc2 %1, $10\n\t" \
            "mtc2 %2, $11\n\t" \
            ".set reorder" \
            : : "r"(c0), "r"(c1), "r"(c2)); \
    } \
    __asm__ volatile ("ctc2 %0, $16" : : "r"((m1 & 0xfff) | ((m2 & 0xfff) << 16))); \
    m1 >>= 12; \
    m2 >>= 12; \
    __asm__ volatile ("ctc2 %0, $17" : : "r"((m3 & 0xfff) | ((m1 & 0xfff) << 16))); \
    m3 >>= 12; \
    m1 >>= 12; \
    __asm__ volatile ("ctc2 %0, $18" : : "r"((m2 & 0xfff) | ((m3 & 0xfff) << 16))); \
    m2 >>= 12; \
    m3 >>= 12; \
    { \
        register int lo __asm__("$2"); \
        register int hi __asm__("$3"); \
        lo = m1 & 0xffff; \
        hi = m2 << 16; \
        __asm__ volatile ("ctc2 %0, $19" : : "r"(lo | hi)); \
    } \
    __asm__ volatile ("ctc2 %0, $20" : : "r"(m3)); \
    r0 = *(int *)&(ctx)->mv_mat[0]; \
    r1 = *(int *)&(ctx)->mv_mat[4]; \
    __asm__ volatile ("nop; nop; c2 0x45e012"); \
    r2 = *(int *)&(ctx)->mv_mat[8]; \
    __asm__ volatile ( \
        ".set noreorder\n\t" \
        "ctc2 %3, $0\n\t" \
        "ctc2 %4, $2\n\t" \
        "ctc2 %5, $4\n\t" \
        "mfc2 %0, $25\n\t" \
        "mfc2 %1, $26\n\t" \
        "mfc2 %2, $27\n\t" \
        ".set reorder" \
        : "=r"(n1), "=r"(n2), "=r"(n3) \
        : "r"(r0), "r"(r1), "r"(r2)); \
    n1 >>= 12; \
    n2 += n1; \
    n2 >>= 12; \
    n3 += n2; \
    (out) = n3; \
} while (0)

#define COURSE_BBOX3_CHECK_R(rx0, rx1, rxc1, rcap, sx0, sx1, sx2, sy0, sy1, sy2, flg, on_reject) do { \
    { \
        register int minv __asm__(rx0); \
        register int x1 __asm__(rx1); \
        register int c1 __asm__(rxc1); \
        register int c2 __asm__("$5"); \
        register int x2 __asm__("$6"); \
        register int maxv __asm__("$7"); \
        register int cap __asm__(rcap); \
        register int lim __asm__("$2"); \
        register int span __asm__("$3"); \
        minv = sx0; x1 = sx1; x2 = sx2; __asm__ ("" : "=r"(minv), "=r"(x1), "=r"(x2) : "0"(minv), "1"(x1), "2"(x2)); maxv = minv; \
        c1 = x1 < minv; c2 = minv < x1; \
        if (c1) minv = x1; if (c2) maxv = x1; \
        c1 = x2 < minv; c2 = maxv < x2; \
        if (c1) minv = x2; cap = 1023; if (c2) maxv = x2; \
        lim = ctx->scr_w; span = maxv - minv; \
        if (maxv <= 0) on_reject; \
        { register int _lt __asm__("$2"); _lt = minv < lim; if (!_lt) on_reject; } \
        { register int _d __asm__("$2"); _d = cap - span; flg |= _d; } \
    } \
    { \
        register int minv __asm__("$2"); \
        register int x1 __asm__("$3"); \
        register int c1 __asm__("$4"); \
        register int c2 __asm__("$5"); \
        register int x2 __asm__("$6"); \
        register int maxv __asm__("$7"); \
        int lim, span, cap; \
        minv = sy0; x1 = sy1; x2 = sy2; __asm__ ("" : "=r"(minv), "=r"(x1), "=r"(x2) : "0"(minv), "1"(x1), "2"(x2)); maxv = minv; \
        c1 = x1 < minv; c2 = minv < x1; \
        if (c1) minv = x1; if (c2) maxv = x1; \
        c1 = x2 < minv; c2 = maxv < x2; \
        if (c1) minv = x2; cap = 511; if (c2) maxv = x2; \
        lim = ctx->scr_h; span = maxv - minv; \
        if (maxv <= 0 || minv >= lim) on_reject; \
        { register int _d __asm__("$2"); _d = cap - span; flg |= _d; } \
    } \
} while (0)

#define COURSE_BBOX3_CHECK(sx0, sx1, sx2, sy0, sy1, sy2, flg, on_reject) \
    COURSE_BBOX3_CHECK_R("$4", "$2", "$3", "$8", sx0, sx1, sx2, sy0, sy1, sy2, flg, on_reject)

#define COURSE_BBOX3_CHECK_GT3(sx0, sx1, sx2, sy0, sy1, sy2, flg, on_reject) \
    COURSE_BBOX3_CHECK_R("$4", "$2", "$3", "$9", sx0, sx1, sx2, sy0, sy1, sy2, flg, on_reject)

#define COURSE_BBOX3_CHECK_FT3(sx0, sx1, sx2, sy0, sy1, sy2, flg, opz_abs, on_reject) do { \
    { \
        register int minv __asm__("$2"); \
        register int x1 __asm__("$3"); \
        register int c1 __asm__("$4"); \
        register int c2 __asm__("$5"); \
        register int x2 __asm__("$6"); \
        register int maxv __asm__("$7"); \
        int lim, span, cap; \
        minv = sx0; x1 = sx1; x2 = sx2; __asm__ ("" : "=r"(minv), "=r"(x1), "=r"(x2) : "0"(minv), "1"(x1), "2"(x2)); maxv = minv; \
        c1 = x1 < minv; c2 = minv < x1; \
        if (c1) minv = x1; if (c2) maxv = x1; \
        c1 = x2 < minv; c2 = maxv < x2; \
        if (c1) minv = x2; cap = 1023; if (c2) maxv = x2; \
        lim = ctx->scr_w; span = maxv - minv; \
        if (maxv <= 0 || minv >= lim) on_reject; \
        { register int _d __asm__("$2"); _d = cap - span; flg |= _d; } \
    } \
    { \
        register int minv __asm__("$2"); \
        register int x1 __asm__("$3"); \
        register int c1 __asm__("$4"); \
        register int c2 __asm__("$5"); \
        register int x2 __asm__("$6"); \
        register int maxv __asm__("$7"); \
        int lim, span, cap; \
        minv = sy0; x1 = sy1; x2 = sy2; __asm__ ("" : "=r"(minv), "=r"(x1), "=r"(x2) : "0"(minv), "1"(x1), "2"(x2)); maxv = minv; \
        c1 = x1 < minv; c2 = minv < x1; \
        if (c1) minv = x1; if (c2) maxv = x1; \
        c1 = x2 < minv; c2 = maxv < x2; \
        if (c1) minv = x2; cap = 511; if (c2) maxv = x2; \
        lim = ctx->scr_h; span = maxv - minv; \
        if (maxv <= 0 || minv >= lim) on_reject; \
        { register int _sm __asm__("$2"); _sm = (opz_abs) < 800; if (!_sm) flg = -1; } \
        { register int _d __asm__("$2"); _d = cap - span; flg |= _d; } \
    } \
} while (0)

#define COURSE_BBOX4_CHECK_R(rx0, rx1, rxc1, sx0, sx1, sx2, sx3, sy0, sy1, sy2, sy3, flg, on_reject) do { \
    { \
        register int minv __asm__(rx0); \
        register int x1 __asm__(rx1); \
        register int c1 __asm__(rxc1); \
        register int x2 __asm__("$5"); \
        register int maxv __asm__("$6"); \
        register int c2 __asm__("$7"); \
        int lim, span, cap; \
        minv = sx0; x1 = sx1; maxv = minv; \
        c1 = x1 < minv; c2 = minv < x1; \
        if (c1) minv = x1; x2 = sx2; if (c2) maxv = x1; \
        c1 = x2 < minv; c2 = maxv < x2; \
        if (c1) minv = x2; x1 = sx3; if (c2) maxv = x2; \
        c1 = x1 < minv; c2 = maxv < x1; \
        if (c1) minv = x1; cap = 1023; if (c2) maxv = x1; \
        lim = ctx->scr_w; span = maxv - minv; \
        if (maxv <= 0) on_reject; \
        { register int _lt __asm__("$2"); _lt = minv < lim; if (!_lt) on_reject; } \
        { register int _d __asm__("$2"); _d = cap - span; flg |= _d; } \
    } \
    { \
        register int minv __asm__("$2"); \
        register int x1 __asm__("$3"); \
        register int c1 __asm__("$4"); \
        register int x2 __asm__("$5"); \
        register int maxv __asm__("$6"); \
        register int c2 __asm__("$7"); \
        int lim, span, cap; \
        minv = sy0; x1 = sy1; maxv = minv; \
        c1 = x1 < minv; c2 = minv < x1; \
        if (c1) minv = x1; x2 = sy2; if (c2) maxv = x1; \
        c1 = x2 < minv; c2 = maxv < x2; \
        if (c1) minv = x2; x1 = sy3; if (c2) maxv = x2; \
        c1 = x1 < minv; c2 = maxv < x1; \
        if (c1) minv = x1; cap = 511; if (c2) maxv = x1; \
        lim = ctx->scr_h; span = maxv - minv; \
        if (maxv <= 0 || minv >= lim) on_reject; \
        { register int _d __asm__("$2"); _d = cap - span; flg |= _d; } \
    } \
} while (0)

#define COURSE_BBOX4_CHECK(sx0, sx1, sx2, sx3, sy0, sy1, sy2, sy3, flg, on_reject) \
    COURSE_BBOX4_CHECK_R("$4", "$2", "$3", sx0, sx1, sx2, sx3, sy0, sy1, sy2, sy3, flg, on_reject)

#define COURSE_BBOX4_CHECK_G(sx0, sx1, sx2, sx3, sy0, sy1, sy2, sy3, flg, on_reject) \
    COURSE_BBOX4_CHECK_R("$2", "$3", "$4", sx0, sx1, sx2, sx3, sy0, sy1, sy2, sy3, flg, on_reject)

#define COURSE_TRI_MINMAX_Z(minz, maxz, z1, z2) do { \
    register int _c1 __asm__("$2"); \
    register int _c2 __asm__("$3"); \
    maxz = minz; \
    _c1 = (z1) < minz; _c2 = minz < (z1); \
    if (_c1) minz = (z1); \
    if (_c2) maxz = (z1); \
    _c1 = (z2) < minz; _c2 = maxz < (z2); \
    if (_c1) minz = (z2); \
    if (_c2) maxz = (z2); \
} while (0)

#define COURSE_QUAD_MINMAX_Z(minz, maxz, z1, z2, neg_var) do { \
    register int _c1 __asm__("$2"); \
    register int _c2 __asm__("$3"); \
    maxz = minz; \
    _c1 = (z1) < minz; _c2 = minz < (z1); \
    if (_c1) minz = (z1); \
    if (_c2) maxz = (z1); \
    _c1 = (z2) < minz; _c2 = maxz < (z2); \
    if (_c1) minz = (z2); \
    neg_var = -(neg_var); \
    if (_c2) maxz = (z2); \
} while (0)

CourseMesh *draw_scene_mesh_clipped(CourseRenderCtx *ctx_arg, CourseMesh *mesh_arg)
{
    register CourseRenderCtx *ctx __asm__("$16");
    register CourseMesh *mesh __asm__("$2");
    volatile int nofog_spill;

    ctx = ctx_arg;
    mesh = mesh_arg;
    __asm__ ("" : "=r"(ctx), "=r"(mesh) : "0"(ctx), "1"(mesh));

    /* 1. POLY_F3 */
    {
        register int count __asm__("$24");
        register unsigned char *poly __asm__("$13");
        count = mesh->n_f3;
        poly = ctx->poly_ptr;
        if (count != 0) {
            register unsigned int *pkt __asm__("$9");
            register unsigned int hdr __asm__("$12");
            register unsigned char *verts __asm__("$3");
            register unsigned char *v0 __asm__("$18");
            register unsigned char *v1 __asm__("$17");
            register unsigned char *v2 __asm__("$25");
            pkt = ctx->pkt;
            hdr = *(unsigned int *)poly;
            verts = ctx->verts;
            { register unsigned int _i __asm__("$2"); _i = (hdr & 0x3ff) << 3; v0 = verts + _i; }
            { register unsigned int _i __asm__("$2"); _i = (hdr >> 7) & 0x1ff8; v1 = verts + _i; }
            { register unsigned int _i __asm__("$2"); _i = (hdr >> 17) & 0x1ff8; v2 = verts + _i; }
            __asm__ ("" : "=r"(count) : "0"(count));
            if (count != 0) {
                do {
                    register int flg __asm__("$15");
                    register int minz __asm__("$8");
                    register int maxz __asm__("$11");
                    register int sz2 __asm__("$4");
                    register int sz3 __asm__("$5");
                    register int cull __asm__("$4");
                    
                    register int ot_bias __asm__("$14");
                    register int near_z __asm__("$10");
                    register int hdr_sh __asm__("$19");
                    register unsigned int cur_hdr __asm__("$6");
                    register unsigned int w1 __asm__("$7");
                    register unsigned int nofog __asm__("$20");
                    register unsigned int *ot_e __asm__("$10");
                    GTE_LOAD_V012(v2, v1, v0);
                    count--;
                    cur_hdr = hdr;
                    GTE_RTPT();
                    hdr = *(unsigned int *)(poly + 12);
                    w1 = *(unsigned int *)(poly + 4);
                    {
                        register unsigned int _i __asm__("$2");
                        _i = (hdr & 0x3ff) << 3;
                        __asm__ volatile ("" : "=r"(_i) : "0"(_i));
                        hdr_sh = (int)(cur_hdr << 1);
                        verts = ctx->verts;
                        near_z = ctx->near_z;
                        v0 = verts + _i;
                        _i = (hdr >> 7) & 0x1ff8;
                        v1 = verts + _i;
                        _i = (hdr >> 17) & 0x1ff8;
                        v2 = verts + _i;
                    }
                    __asm__ volatile ("cfc2 %0, $31" : "=r"(flg));
                    GTE_MFC2(17, minz);
                    GTE_MFC2(18, sz2);
                    GTE_MFC2(19, sz3);
                    { register int _s __asm__("$2"); _s = hdr_sh >> 31; ot_bias = _s & 0x60; }
                    GTE_NCLIP();
                    COURSE_TRI_MINMAX_Z(minz, maxz, sz2, sz3);
                    nofog = w1 & 0x400;
                    GTE_MFC2(24, cull);
                    {
                        register int _lt __asm__("$2");
                        _lt = maxz < near_z;
                        GTE_SWC2(12, *(int *)&COURSE_CLIP_V(ctx)[2].sx);
                        if (!_lt) {
                            cull &= (int)cur_hdr;
                            if (flg < 0) {
                                cull = 0;
                                if ((int)cur_hdr < 0) {
                                    __asm__ volatile (
                                        "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                        "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                        "swc2 $4, %4\n\tswc2 $5, %5"
                                        : "=m"(*(int *)&COURSE_CLIP_V(ctx)[2].pos.vx), "=m"(*(int *)&COURSE_CLIP_V(ctx)[2].pos.vz),
                                          "=m"(*(int *)&COURSE_CLIP_V(ctx)[1].pos.vx), "=m"(*(int *)&COURSE_CLIP_V(ctx)[1].pos.vz),
                                          "=m"(*(int *)&COURSE_CLIP_V(ctx)[0].pos.vx), "=m"(*(int *)&COURSE_CLIP_V(ctx)[0].pos.vz));
                                    COURSE_CLIP_BACKFACE_TEST(ctx, &COURSE_CLIP_V(ctx)[1].pos, &COURSE_CLIP_V(ctx)[0].pos, &COURSE_CLIP_V(ctx)[2].pos, cull);
                                }
                            }
                            GTE_SWC2(13, *(int *)&COURSE_CLIP_V(ctx)[1].sx);
                            if (cull >= 0) {
                                register int z __asm__("$4");
                                register int fog __asm__("$2");
                                register int sh __asm__("$2");
                                sh = ctx->pos_shift;
                                z = maxz << sh;
                                if (hdr_sh >= 0) z = minz << sh;
                                z >>= 13;
                                {
                                    register int _lt4k __asm__("$2");
                                    _lt4k = z < 4096;
                                    GTE_SWC2(14, *(int *)&COURSE_CLIP_V(ctx)[0].sx);
                                    if (!_lt4k) z = 4095;
                                }
                                fog = 0;
                                if (nofog == 0) {
                                    register unsigned short *flut __asm__("$3");
                                    register unsigned int _fi __asm__("$2");
                                    flut = ctx->fog_lut;
                                    _fi = z << 1;
                                    fog = *(unsigned short *)(_fi + (unsigned int)flut);
                                }
                                __asm__ volatile (
                                    ".set noreorder\n\t"
                                    "lwc2 $6, 8(%0)\n\t"
                                    "mtc2 %1, $8\n\t"
                                    ".set reorder"
                                    : : "r"(poly), "r"(fog));
                                {
                                    register unsigned int *ot __asm__("$3");
                                    register unsigned int _o __asm__("$2");
                                    ot = ctx->ot;
                                    __asm__ volatile ("" : "=r"(ot) : "0"(ot));
                                    ot_bias += z;
                                    __asm__ volatile ("" : "=r"(ot_bias) : "0"(ot_bias));
                                    __asm__ volatile ("nop; nop; c2 0x780010");
                                    _o = ot_bias << 2;
                                    ot_e = (unsigned int *)((unsigned char *)ot + _o);
                                }
                                COURSE_BBOX3_CHECK(COURSE_CLIP_V(ctx)[0].sx, COURSE_CLIP_V(ctx)[1].sx, COURSE_CLIP_V(ctx)[2].sx,
                                            COURSE_CLIP_V(ctx)[0].sy, COURSE_CLIP_V(ctx)[1].sy, COURSE_CLIP_V(ctx)[2].sy,
                                            flg, goto L_f3_skip);
                                if (flg < 0) {
                                    ctx->poly_ptr = poly;
                                    ctx->save_count = count;
                                    ctx->save_hdr = hdr;
                                    ctx->save_v0 = v0;
                                    ctx->save_v1 = v1;
                                    ctx->save_v2 = v2;
                                    ctx->clip_ot = ot_e;
                                    ctx->clip_pkt = pkt;
                                    ctx->u184.clip_nverts = 3;
                                    GTE_SWC2_V(22, ctx->clip_rgb);
                                    __asm__ volatile (
                                        "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                        "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                        "swc2 $4, %4\n\tswc2 $5, %5"
                                        : "=m"(*(int *)&COURSE_CLIP_V(ctx)[2].pos.vx), "=m"(*(int *)&COURSE_CLIP_V(ctx)[2].pos.vz),
                                          "=m"(*(int *)&COURSE_CLIP_V(ctx)[1].pos.vx), "=m"(*(int *)&COURSE_CLIP_V(ctx)[1].pos.vz),
                                          "=m"(*(int *)&COURSE_CLIP_V(ctx)[0].pos.vx), "=m"(*(int *)&COURSE_CLIP_V(ctx)[0].pos.vz));
                                    clip_poly_flat(ctx);
                                    pkt = (unsigned int *)ctx->clip_pkt_out;
                                    poly = ctx->poly_ptr;
                                    count = ctx->save_count;
                                    hdr = ctx->save_hdr;
                                    v0 = ctx->save_v0;
                                    v1 = ctx->save_v1;
                                    v2 = ctx->save_v2;
                                } else {
                                    pkt[0] = 0x04000000;
                                    ADD_PRIM(ot_e, pkt);
                                    GTE_SWC2_V(12, pkt[4]);
                                    GTE_SWC2_V(13, pkt[3]);
                                    GTE_SWC2_V(14, pkt[2]);
                                    GTE_SWC2_V(22, pkt[1]);
                                    pkt += 5;
                                }
                            }
                        }
                    }
                L_f3_skip:
                    poly += 12;
                } while (count != 0);
            }
            mesh = ctx->mesh;
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    /* 2. POLY_F4 */
    {
        register int count __asm__("$25");
        register unsigned char *poly __asm__("$14");
        count = mesh->n_f4;
        poly = ctx->poly_ptr;
        if (count != 0) {
            register unsigned int *pkt __asm__("$11");
            register unsigned int hdr __asm__("$12");
            register unsigned char *verts __asm__("$7");
            register unsigned char *v0 __asm__("$20");
            register unsigned char *v1 __asm__("$19");
            register unsigned char *v2 __asm__("$18");
            pkt = ctx->pkt;
            hdr = *(unsigned int *)poly;
            verts = ctx->verts;
            { register unsigned int _i __asm__("$2"); _i = (hdr & 0x3ff) << 3; v0 = verts + _i; }
            { register unsigned int _i __asm__("$2"); _i = (hdr >> 7) & 0x1ff8; v1 = verts + _i; }
            { register unsigned int _i __asm__("$2"); _i = (hdr >> 17) & 0x1ff8; v2 = verts + _i; }
            __asm__ ("" : "=r"(count) : "0"(count));
            if (count != 0) {
                do {
                    register int rtpt_flag __asm__("$17");
                    register int flg __asm__("$13");
                    register int minz __asm__("$8");
                    register int maxz __asm__("$9");
                    register int near_z __asm__("$13");
                    register int shift __asm__("$15");
                    register int hdr_sh __asm__("$24");
                    register unsigned int cur_hdr __asm__("$10");
                    register unsigned short *fog_lut __asm__("$21");
                    register unsigned int *ot_e __asm__("$8");
                                        register unsigned int nofog __asm__("$22");
register unsigned int w1 __asm__("$3");
                    register unsigned int v3_w0 __asm__("$4");
                    register unsigned int v3_w1 __asm__("$5");
                    register int opz1 __asm__("$4");
                    register int opz2 __asm__("$2");
                    register int sz2 __asm__("$5");
                    register int sz3 __asm__("$6");
                    register int cull __asm__("$4");
                    int rtps_flag, sz4;
                    GTE_LWC2_V3_SAVE0(v1, v2, v0, *(int *)&COURSE_CLIP_V(ctx)[1].pos.vx, *(int *)&COURSE_CLIP_V(ctx)[1].pos.vz);
                    verts = ctx->verts;
                    __asm__ volatile ("" : "=r"(verts) : "0"(verts));
                    cur_hdr = hdr;
                    GTE_RTPT();
                    w1 = *(unsigned int *)(poly + 4);
                    hdr = *(unsigned int *)(poly + 12);
                    {
                        register unsigned int *v3 __asm__("$2");
                        v3 = (unsigned int *)(verts + ((w1 & 0x3ff) << 3));
                        v3_w0 = v3[0];
                        v3_w1 = v3[1];
                    }
                    GTE_SWC2_V(12, *(int *)&COURSE_CLIP_V(ctx)[1].sx);
                    GTE_SWC2_V(12, pkt[3]);
                    __asm__ volatile ("cfc2 %0, $31" : "=r"(rtpt_flag));
                    near_z = ctx->near_z;
                    __asm__ volatile ("" : "=r"(near_z) : "0"(near_z));
                    count--;
                    GTE_NCLIP();
                    {
                        register unsigned int _i __asm__("$2");
                        _i = (hdr & 0x3ff) << 3; v0 = verts + _i;
                        _i = (hdr >> 7) & 0x1ff8; v1 = verts + _i;
                    }
                    __asm__ volatile (
                        ".set noreorder\n\t"
                        "mtc2 %1, $0\n\t"
                        "mtc2 %2, $1\n\t"
                        "mfc2 %0, $24\n\t"
                        ".set reorder"
                        : "=r"(opz1) : "r"(v3_w0), "r"(v3_w1));
                    GTE_MFC2(17, minz);
                    GTE_MFC2(18, sz2);
                    GTE_MFC2(19, sz3);
                    hdr_sh = (int)(cur_hdr << 1);
                    nofog = w1 & 0x400;
                    GTE_RTPS();
                    {
                        register unsigned int _i __asm__("$2");
                        _i = (hdr >> 17) & 0x1ff8; v2 = verts + _i;
                    }
                    COURSE_QUAD_MINMAX_Z(minz, maxz, sz2, sz3, opz1);
                    __asm__ volatile ("cfc2 %0, $31" : "=r"(rtps_flag));
                    GTE_MFC2(19, sz4);
                    shift = ctx->pos_shift;
                    fog_lut = ctx->fog_lut;
                    GTE_NCLIP();
                    {
                        register int _c __asm__("$2");
                        _c = maxz < sz4;
                        if (_c) maxz = sz4;
                        _c = sz4 < minz;
                        if (_c) minz = sz4;
                    }
                    {
                        register int _lt __asm__("$2");
                        _lt = maxz < near_z;
                        flg = rtpt_flag | rtps_flag;
                        if (!_lt) {
                            GTE_MFC2(24, opz2);
                            
                            GTE_SWC2_V(12, *(int *)&COURSE_CLIP_V(ctx)[2].sx);
                            opz1 &= opz2; cull = opz1 & (int)cur_hdr;
                            if (flg < 0) {
                                cull = 0;
                                if ((int)cur_hdr < 0) {
                                    __asm__ volatile (
                                        "swc2 $2, %0\n\tswc2 $3, %1\n\t"
                                        "swc2 $4, %2\n\tswc2 $5, %3"
                                        : "=m"(*(int *)&COURSE_CLIP_V(ctx)[2].pos.vx), "=m"(*(int *)&COURSE_CLIP_V(ctx)[2].pos.vz),
                                          "=m"(*(int *)&COURSE_CLIP_V(ctx)[0].pos.vx), "=m"(*(int *)&COURSE_CLIP_V(ctx)[0].pos.vz));
                                    COURSE_CLIP_BACKFACE_TEST(ctx, &COURSE_CLIP_V(ctx)[1].pos, &COURSE_CLIP_V(ctx)[0].pos, &COURSE_CLIP_V(ctx)[2].pos, cull);
                                }
                            }
                            GTE_SWC2(13, *(int *)&COURSE_CLIP_V(ctx)[0].sx);
                            if (cull >= 0) {
                                register int z __asm__("$3");
                                register int fog __asm__("$2");
                                z = maxz << shift;
                                if (hdr_sh >= 0) z = minz << shift;
                                z >>= 13;
                                {
                                    register int _lt4k __asm__("$2");
                                    _lt4k = z < 4096;
                                    GTE_SWC2(14, *(int *)&COURSE_CLIP_V(ctx)[3].sx);
                                    if (!_lt4k) z = 4095;
                                }
                                {
                                    fog = 0;
                                    if (nofog == 0) {
                                        fog = fog_lut[z];
                                    }
                                }
                                __asm__ volatile (
                                    ".set noreorder\n\t"
                                    "lwc2 $6, 8(%0)\n\t"
                                    "mtc2 %1, $8\n\t"
                                    ".set reorder"
                                    : : "r"(poly), "r"(fog));
                                {
                                    register int ot_bias __asm__("$2");
                                    register unsigned int *ot __asm__("$3");
                                    register int minv __asm__("$4");
                                    register int x1 __asm__("$2");
                                    register int c1 __asm__("$3");
                                    register int x2 __asm__("$5");
                                    register int maxv __asm__("$6");
                                    register int c2 __asm__("$7");
                                    int lim, span, cap;
                                    ot_bias = (hdr_sh >> 31) & 0x60;
                                    __asm__ volatile ("nop; nop; c2 0x780010");
                                    ot_bias = (ot_bias + z) << 2;
                                    __asm__ volatile ("" : "=r"(ot_bias) : "0"(ot_bias));
                                    ot = ctx->ot;
                                    minv = COURSE_CLIP_V(ctx)[0].sx;
                                    ot_e = (unsigned int *)((unsigned char *)ot + ot_bias);
                                    x1 = COURSE_CLIP_V(ctx)[1].sx; maxv = minv;
                                    c1 = x1 < minv; c2 = minv < x1;
                                    if (c1) minv = x1; x2 = COURSE_CLIP_V(ctx)[2].sx; if (c2) maxv = x1;
                                    c1 = x2 < minv; c2 = maxv < x2;
                                    if (c1) minv = x2; x1 = COURSE_CLIP_V(ctx)[3].sx; if (c2) maxv = x2;
                                    c1 = x1 < minv; c2 = maxv < x1;
                                    if (c1) minv = x1; cap = 1023; if (c2) maxv = x1;
                                    lim = ctx->scr_w; span = maxv - minv;
                                    if (maxv <= 0) goto L_f4_skip;
                                    { register int _lt __asm__("$2"); _lt = minv < lim; if (!_lt) goto L_f4_skip; }
                                    { register int _d __asm__("$2"); _d = cap - span; flg |= _d; }
                                }
                                {
                                    register int minv __asm__("$2");
                                    register int x1 __asm__("$3");
                                    register int c1 __asm__("$4");
                                    register int x2 __asm__("$5");
                                    register int maxv __asm__("$6");
                                    register int c2 __asm__("$7");
                                    int lim, span, cap;
                                    minv = COURSE_CLIP_V(ctx)[0].sy; x1 = COURSE_CLIP_V(ctx)[1].sy; maxv = minv;
                                    c1 = x1 < minv; c2 = minv < x1;
                                    if (c1) minv = x1; x2 = COURSE_CLIP_V(ctx)[2].sy; if (c2) maxv = x1;
                                    c1 = x2 < minv; c2 = maxv < x2;
                                    if (c1) minv = x2; x1 = COURSE_CLIP_V(ctx)[3].sy; if (c2) maxv = x2;
                                    c1 = x1 < minv; c2 = maxv < x1;
                                    if (c1) minv = x1; cap = 511; if (c2) maxv = x1;
                                    lim = ctx->scr_h; span = maxv - minv;
                                    if (maxv <= 0 || minv >= lim) goto L_f4_skip;
                                    { register int _d __asm__("$2"); _d = cap - span; flg |= _d; }
                                }
                                if (flg < 0) {
                                    ctx->poly_ptr = poly;
                                    ctx->save_count = count;
                                    ctx->save_hdr = hdr;
                                    ctx->save_v0 = v0;
                                    ctx->save_v1 = v1;
                                    ctx->save_v2 = v2;
                                    ctx->clip_ot = ot_e;
                                    ctx->clip_pkt = pkt;
                                    ctx->u184.clip_nverts = 4;
                                    GTE_SWC2_V(22, ctx->clip_rgb);
                                    __asm__ volatile (
                                        "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                        "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                        "swc2 $4, %4\n\tswc2 $5, %5"
                                        : "=m"(*(int *)&COURSE_CLIP_V(ctx)[3].pos.vx), "=m"(*(int *)&COURSE_CLIP_V(ctx)[3].pos.vz),
                                          "=m"(*(int *)&COURSE_CLIP_V(ctx)[2].pos.vx), "=m"(*(int *)&COURSE_CLIP_V(ctx)[2].pos.vz),
                                          "=m"(*(int *)&COURSE_CLIP_V(ctx)[0].pos.vx), "=m"(*(int *)&COURSE_CLIP_V(ctx)[0].pos.vz));
                                    clip_poly_flat(ctx);
                                    pkt = (unsigned int *)ctx->clip_pkt_out;
                                    poly = ctx->poly_ptr;
                                    count = ctx->save_count;
                                    hdr = ctx->save_hdr;
                                    v0 = ctx->save_v0;
                                    v1 = ctx->save_v1;
                                    v2 = ctx->save_v2;
                                } else {
                                    pkt[0] = 0x05000000;
                                    ADD_PRIM(ot_e, pkt);
                                    GTE_SWC2_V(12, pkt[5]);
                                    GTE_SWC2_V(13, pkt[2]);
                                    GTE_SWC2_V(14, pkt[4]);
                                    GTE_SWC2_V(22, pkt[1]);
                                    pkt += 6;
                                }
                            }
                        }
                    }
                L_f4_skip:
                    poly += 12;
                } while (count != 0);
            }
            mesh = ctx->mesh;
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    /* 3. POLY_G3 */
    {
        register int count __asm__("$24");
        register unsigned char *poly __asm__("$12");
        count = mesh->n_g3;
        poly = ctx->poly_ptr;
        if (count != 0) {
            register unsigned int *pkt __asm__("$9");
            register unsigned int hdr __asm__("$13");
            register unsigned char *verts __asm__("$3");
            register unsigned char *v0 __asm__("$25");
            register unsigned char *v1 __asm__("$18");
            register unsigned char *v2 __asm__("$17");
            pkt = ctx->pkt;
            hdr = *(unsigned int *)poly;
            verts = ctx->verts;
            { register unsigned int _i __asm__("$2"); _i = (hdr & 0x3ff) << 3; v0 = verts + _i; }
            { register unsigned int _i __asm__("$2"); _i = (hdr >> 7) & 0x1ff8; v1 = verts + _i; }
            { register unsigned int _i __asm__("$2"); _i = (hdr >> 17) & 0x1ff8; v2 = verts + _i; }
            __asm__ ("" : "=r"(count) : "0"(count));
            if (count != 0) {
                do {
                    register int flg __asm__("$15");
                    register int minz __asm__("$8");
                    register int maxz __asm__("$11");
                    register int sz2 __asm__("$4");
                    register int sz3 __asm__("$5");
                    register int cull __asm__("$4");
                    
                    register int ot_bias __asm__("$14");
                    register int near_z __asm__("$10");
                    register int hdr_sh __asm__("$19");
                    register unsigned int cur_hdr __asm__("$6");
                    register unsigned int w1 __asm__("$7");
                    register unsigned int nofog __asm__("$20");
                    register unsigned int *ot_e __asm__("$10");
                    GTE_LOAD_V012(v2, v1, v0);
                    count--;
                    cur_hdr = hdr;
                    GTE_RTPT();
                    hdr = *(unsigned int *)(poly + 20);
                    w1 = *(unsigned int *)(poly + 4);
                    {
                        register unsigned int _i __asm__("$2");
                        _i = (hdr & 0x3ff) << 3;
                        __asm__ volatile ("" : "=r"(_i) : "0"(_i));
                        hdr_sh = (int)(cur_hdr << 1);
                        verts = ctx->verts;
                        near_z = ctx->near_z;
                        v0 = verts + _i;
                        _i = (hdr >> 7) & 0x1ff8;
                        v1 = verts + _i;
                        _i = (hdr >> 17) & 0x1ff8;
                        v2 = verts + _i;
                    }
                    __asm__ volatile ("cfc2 %0, $31" : "=r"(flg));
                    GTE_MFC2(17, minz);
                    GTE_MFC2(18, sz2);
                    GTE_MFC2(19, sz3);
                    { register int _s __asm__("$2"); _s = hdr_sh >> 31; ot_bias = _s & 0x60; }
                    GTE_NCLIP();
                    COURSE_TRI_MINMAX_Z(minz, maxz, sz2, sz3);
                    nofog = w1 & 0x400;
                    GTE_MFC2(24, cull);
                    {
                        register int _lt __asm__("$2");
                        _lt = maxz < near_z;
                        GTE_SWC2(12, *(int *)&COURSE_CLIP_V(ctx)[2].sx);
                        if (!_lt) {
                            cull &= (int)cur_hdr;
                            if (flg < 0) {
                                cull = 0;
                                if ((int)cur_hdr < 0) {
                                    __asm__ volatile (
                                        "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                        "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                        "swc2 $4, %4\n\tswc2 $5, %5"
                                        : "=m"(*(int *)&COURSE_CLIP_V(ctx)[2].pos.vx), "=m"(*(int *)&COURSE_CLIP_V(ctx)[2].pos.vz),
                                          "=m"(*(int *)&COURSE_CLIP_V(ctx)[1].pos.vx), "=m"(*(int *)&COURSE_CLIP_V(ctx)[1].pos.vz),
                                          "=m"(*(int *)&COURSE_CLIP_V(ctx)[0].pos.vx), "=m"(*(int *)&COURSE_CLIP_V(ctx)[0].pos.vz));
                                    COURSE_CLIP_BACKFACE_TEST(ctx, &COURSE_CLIP_V(ctx)[1].pos, &COURSE_CLIP_V(ctx)[0].pos, &COURSE_CLIP_V(ctx)[2].pos, cull);
                                }
                            }
                            GTE_SWC2(13, *(int *)&COURSE_CLIP_V(ctx)[1].sx);
                            if (cull >= 0) {
                                register int z __asm__("$4");
                                register int fog __asm__("$3");
                                register int sh __asm__("$2");
                                sh = ctx->pos_shift;
                                z = maxz << sh;
                                if (hdr_sh >= 0) z = minz << sh;
                                z >>= 13;
                                {
                                    register int _lt4k __asm__("$2");
                                    _lt4k = z < 4096;
                                    GTE_SWC2(14, *(int *)&COURSE_CLIP_V(ctx)[0].sx);
                                    if (!_lt4k) z = 4095;
                                }
                                fog = 0;
                                if (nofog == 0) {
                                    register unsigned short *flut __asm__("$3");
                                    register unsigned int _fi __asm__("$2");
                                    flut = ctx->fog_lut;
                                    _fi = z << 1;
                                    fog = *(unsigned short *)(_fi + (unsigned int)flut);
                                }
                                {
                                    register unsigned int c0 __asm__("$2");
                                    register unsigned int *ot __asm__("$3");
                                    register unsigned int _o __asm__("$2");
                                    c0 = *(unsigned int *)(poly + 8);
                                    __asm__ volatile (
                                        ".set noreorder\n\t"
                                        "lwc2 $21, 12(%0)\n\t"
                                        "lwc2 $22, 16(%0)\n\t"
                                        "mtc2 %1, $6\n\t"
                                        "mtc2 %1, $20\n\t"
                                        "mtc2 %2, $8\n\t"
                                        ".set reorder"
                                        : : "r"(poly), "r"(c0), "r"(fog));
                                    ot = ctx->ot;
                                    __asm__ volatile ("" : "=r"(ot) : "0"(ot));
                                    ot_bias += z;
                                    __asm__ volatile ("" : "=r"(ot_bias) : "0"(ot_bias));
                                    __asm__ volatile ("nop; nop; c2 0xf8002a");
                                    _o = ot_bias << 2;
                                    ot_e = (unsigned int *)((unsigned char *)ot + _o);
                                }
                                COURSE_BBOX3_CHECK(COURSE_CLIP_V(ctx)[0].sx, COURSE_CLIP_V(ctx)[1].sx, COURSE_CLIP_V(ctx)[2].sx,
                                            COURSE_CLIP_V(ctx)[0].sy, COURSE_CLIP_V(ctx)[1].sy, COURSE_CLIP_V(ctx)[2].sy,
                                            flg, goto L_g3_skip);
                                if (flg < 0) {
                                    ctx->poly_ptr = poly;
                                    ctx->save_count = count;
                                    ctx->save_hdr = hdr;
                                    ctx->save_v0 = v0;
                                    ctx->save_v1 = v1;
                                    ctx->save_v2 = v2;
                                    ctx->clip_ot = ot_e;
                                    ctx->clip_pkt = pkt;
                                    ctx->u184.clip_nverts = 3;
                                    GTE_SWC2_V(20, ctx->clip_rgb);
                                    GTE_SWC2_V(20, COURSE_CLIP_V(ctx)[0].rgb);
                                    GTE_SWC2_V(21, COURSE_CLIP_V(ctx)[1].rgb);
                                    GTE_SWC2_V(22, COURSE_CLIP_V(ctx)[2].rgb);
                                    __asm__ volatile (
                                        "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                        "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                        "swc2 $4, %4\n\tswc2 $5, %5"
                                        : "=m"(*(int *)&COURSE_CLIP_V(ctx)[2].pos.vx), "=m"(*(int *)&COURSE_CLIP_V(ctx)[2].pos.vz),
                                          "=m"(*(int *)&COURSE_CLIP_V(ctx)[1].pos.vx), "=m"(*(int *)&COURSE_CLIP_V(ctx)[1].pos.vz),
                                          "=m"(*(int *)&COURSE_CLIP_V(ctx)[0].pos.vx), "=m"(*(int *)&COURSE_CLIP_V(ctx)[0].pos.vz));
                                    clip_poly_g(ctx);
                                    pkt = (unsigned int *)ctx->clip_pkt_out;
                                    poly = ctx->poly_ptr;
                                    count = ctx->save_count;
                                    hdr = ctx->save_hdr;
                                    v0 = ctx->save_v0;
                                    v1 = ctx->save_v1;
                                    v2 = ctx->save_v2;
                                } else {
                                    pkt[0] = 0x06000000;
                                    ADD_PRIM(ot_e, pkt);
                                    GTE_SWC2_V(12, pkt[6]);
                                    GTE_SWC2_V(13, pkt[4]);
                                    GTE_SWC2_V(14, pkt[2]);
                                    GTE_SWC2_V(20, pkt[1]);
                                    GTE_SWC2_V(21, pkt[3]);
                                    GTE_SWC2_V(22, pkt[5]);
                                    pkt += 7;
                                }
                            }
                        }
                    }
                L_g3_skip:
                    poly += 20;
                } while (count != 0);
            }
            mesh = ctx->mesh;
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    /* 4. POLY_G4 */
    {
        register int count __asm__("$25");
        register unsigned char *poly __asm__("$12");
        count = mesh->n_g4;
        poly = ctx->poly_ptr;
        if (count != 0) {
            register unsigned int *pkt __asm__("$10");
            register unsigned int hdr __asm__("$13");
            register unsigned char *verts __asm__("$7");
            register unsigned char *v0 __asm__("$20");
            register unsigned char *v1 __asm__("$19");
            register unsigned char *v2 __asm__("$18");
            pkt = ctx->pkt;
            hdr = *(unsigned int *)poly;
            verts = ctx->verts;
            { register unsigned int _i __asm__("$2"); _i = (hdr & 0x3ff) << 3; v0 = verts + _i; }
            { register unsigned int _i __asm__("$2"); _i = (hdr >> 7) & 0x1ff8; v1 = verts + _i; }
            { register unsigned int _i __asm__("$2"); _i = (hdr >> 17) & 0x1ff8; v2 = verts + _i; }
            __asm__ ("" : "=r"(count) : "0"(count));
            if (count != 0) {
                do {
                    register int rtpt_flag __asm__("$17");
                    register int flg __asm__("$14");
                    register int minz __asm__("$8");
                    register int maxz __asm__("$9");
                    register int near_z __asm__("$14");
                    register int shift __asm__("$15");
                    register int hdr_sh __asm__("$24");
                    register unsigned int cur_hdr __asm__("$11");
                    register unsigned short *fog_lut __asm__("$21");
                    register unsigned int *ot_e __asm__("$8");
                                        register unsigned int nofog __asm__("$22");
register unsigned int w1 __asm__("$3");
                    register unsigned int v3_w0 __asm__("$4");
                    register unsigned int v3_w1 __asm__("$5");
                    register int opz1 __asm__("$4");
                    register int opz2 __asm__("$2");
                    register int sz2 __asm__("$5");
                    register int sz3 __asm__("$6");
                    register int cull __asm__("$4");
                    int rtps_flag, sz4;
                    GTE_LWC2_V3_SAVE0(v1, v2, v0, *(int *)&COURSE_CLIP_V(ctx)[1].pos.vx, *(int *)&COURSE_CLIP_V(ctx)[1].pos.vz);
                    verts = ctx->verts;
                    __asm__ volatile ("" : "=r"(verts) : "0"(verts));
                    cur_hdr = hdr;
                    GTE_RTPT();
                    w1 = *(unsigned int *)(poly + 4);
                    hdr = *(unsigned int *)(poly + 24);
                    {
                        register unsigned int *v3 __asm__("$2");
                        v3 = (unsigned int *)(verts + ((w1 & 0x3ff) << 3));
                        v3_w0 = v3[0];
                        v3_w1 = v3[1];
                    }
                    GTE_SWC2_V(12, *(int *)&COURSE_CLIP_V(ctx)[1].sx);
                    GTE_SWC2_V(12, pkt[4]);
                    __asm__ volatile ("cfc2 %0, $31" : "=r"(rtpt_flag));
                    near_z = ctx->near_z;
                    __asm__ volatile ("" : "=r"(near_z) : "0"(near_z));
                    count--;
                    GTE_NCLIP();
                    {
                        register unsigned int _i __asm__("$2");
                        _i = (hdr & 0x3ff) << 3; v0 = verts + _i;
                        _i = (hdr >> 7) & 0x1ff8; v1 = verts + _i;
                    }
                    __asm__ volatile (
                        ".set noreorder\n\t"
                        "mtc2 %1, $0\n\t"
                        "mtc2 %2, $1\n\t"
                        "mfc2 %0, $24\n\t"
                        ".set reorder"
                        : "=r"(opz1) : "r"(v3_w0), "r"(v3_w1));
                    GTE_MFC2(17, minz);
                    GTE_MFC2(18, sz2);
                    GTE_MFC2(19, sz3);
                    hdr_sh = (int)(cur_hdr << 1);
                    nofog = w1 & 0x400;
                    GTE_RTPS();
                    {
                        register unsigned int _i __asm__("$2");
                        _i = (hdr >> 17) & 0x1ff8; v2 = verts + _i;
                    }
                    COURSE_QUAD_MINMAX_Z(minz, maxz, sz2, sz3, opz1);
                    __asm__ volatile ("cfc2 %0, $31" : "=r"(rtps_flag));
                    GTE_MFC2(19, sz4);
                    shift = ctx->pos_shift;
                    fog_lut = ctx->fog_lut;
                    GTE_NCLIP();
                    {
                        register int _c __asm__("$2");
                        _c = maxz < sz4;
                        if (_c) maxz = sz4;
                        _c = sz4 < minz;
                        if (_c) minz = sz4;
                    }
                    {
                        register int _lt __asm__("$2");
                        _lt = maxz < near_z;
                        flg = rtpt_flag | rtps_flag;
                        if (!_lt) {
                            GTE_MFC2(24, opz2);
                            
                            GTE_SWC2_V(12, *(int *)&COURSE_CLIP_V(ctx)[2].sx);
                            opz1 &= opz2; cull = opz1 & (int)cur_hdr;
                            if (flg < 0) {
                                cull = 0;
                                if ((int)cur_hdr < 0) {
                                    __asm__ volatile (
                                        "swc2 $2, %0\n\tswc2 $3, %1\n\t"
                                        "swc2 $4, %2\n\tswc2 $5, %3"
                                        : "=m"(*(int *)&COURSE_CLIP_V(ctx)[2].pos.vx), "=m"(*(int *)&COURSE_CLIP_V(ctx)[2].pos.vz),
                                          "=m"(*(int *)&COURSE_CLIP_V(ctx)[0].pos.vx), "=m"(*(int *)&COURSE_CLIP_V(ctx)[0].pos.vz));
                                    COURSE_CLIP_BACKFACE_TEST(ctx, &COURSE_CLIP_V(ctx)[1].pos, &COURSE_CLIP_V(ctx)[0].pos, &COURSE_CLIP_V(ctx)[2].pos, cull);
                                }
                            }
                            GTE_SWC2(13, *(int *)&COURSE_CLIP_V(ctx)[0].sx);
                            if (cull >= 0) {
                                register int z __asm__("$3");
                                register int fog __asm__("$2");
                                z = maxz << shift;
                                if (hdr_sh >= 0) z = minz << shift;
                                z >>= 13;
                                {
                                    register int _lt4k __asm__("$2");
                                    _lt4k = z < 4096;
                                    GTE_SWC2(14, *(int *)&COURSE_CLIP_V(ctx)[3].sx);
                                    if (!_lt4k) z = 4095;
                                }
                                {
                                    fog = 0;
                                    if (nofog == 0) {
                                        fog = fog_lut[z];
                                    }
                                }
                                __asm__ volatile (
                                    ".set noreorder\n\t"
                                    "lwc2 $6, 8(%0)\n\t"
                                    "mtc2 %1, $8\n\t"
                                    ".set reorder"
                                    : : "r"(poly), "r"(fog));
                                {
                                    register int ot_bias __asm__("$2");
                                    register unsigned int *ot __asm__("$3");
                                    register unsigned int c0 __asm__("$2");
                                    register unsigned int c1 __asm__("$3");
                                    register unsigned int c2 __asm__("$4");
                                    register unsigned int c3 __asm__("$5");
                                    ot_bias = (hdr_sh >> 31) & 0x60;
                                    __asm__ volatile ("nop; nop; c2 0x780010");
                                    ot_bias = (ot_bias + z) << 2;
                                    ot = ctx->ot;
                                    c2 = *(unsigned int *)(poly + 16);
                                    c3 = *(unsigned int *)(poly + 20);
                                    ot_e = (unsigned int *)((unsigned char *)ot + ot_bias);
                                    __asm__ volatile ("" : "=r"(ot_e) : "0"(ot_e));
                                    c1 = *(unsigned int *)(poly + 12);
                                    GTE_MFC2(22, c0);
                                    __asm__ volatile (
                                        ".set noreorder\n\t"
                                        "mtc2 %0, $20\n\t"
                                        "mtc2 %1, $21\n\t"
                                        "mtc2 %2, $22\n\t"
                                        ".set reorder"
                                        : : "r"(c1), "r"(c2), "r"(c3));
                                    ctx->clip_rgb = c0;
                                    COURSE_CLIP_V(ctx)[0].rgb = c0;
                                    __asm__ volatile ("nop; nop; c2 0xf8002a");
                                    pkt[1] = c0;
                                }
                                COURSE_BBOX4_CHECK_G(COURSE_CLIP_V(ctx)[0].sx, COURSE_CLIP_V(ctx)[1].sx, COURSE_CLIP_V(ctx)[2].sx, COURSE_CLIP_V(ctx)[3].sx,
                                            COURSE_CLIP_V(ctx)[0].sy, COURSE_CLIP_V(ctx)[1].sy, COURSE_CLIP_V(ctx)[2].sy, COURSE_CLIP_V(ctx)[3].sy,
                                            flg, goto L_g4_skip);
                                if (flg < 0) {
                                    ctx->poly_ptr = poly;
                                    ctx->save_count = count;
                                    ctx->save_hdr = hdr;
                                    ctx->save_v0 = v0;
                                    ctx->save_v1 = v1;
                                    ctx->save_v2 = v2;
                                    ctx->clip_ot = ot_e;
                                    ctx->clip_pkt = pkt;
                                    ctx->u184.clip_nverts = 4;
                                    GTE_SWC2_V(20, COURSE_CLIP_V(ctx)[1].rgb);
                                    GTE_SWC2_V(21, COURSE_CLIP_V(ctx)[2].rgb);
                                    GTE_SWC2_V(22, COURSE_CLIP_V(ctx)[3].rgb);
                                    __asm__ volatile (
                                        "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                        "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                        "swc2 $4, %4\n\tswc2 $5, %5"
                                        : "=m"(*(int *)&COURSE_CLIP_V(ctx)[3].pos.vx), "=m"(*(int *)&COURSE_CLIP_V(ctx)[3].pos.vz),
                                          "=m"(*(int *)&COURSE_CLIP_V(ctx)[2].pos.vx), "=m"(*(int *)&COURSE_CLIP_V(ctx)[2].pos.vz),
                                          "=m"(*(int *)&COURSE_CLIP_V(ctx)[0].pos.vx), "=m"(*(int *)&COURSE_CLIP_V(ctx)[0].pos.vz));
                                    clip_poly_g(ctx);
                                    pkt = (unsigned int *)ctx->clip_pkt_out;
                                    poly = ctx->poly_ptr;
                                    count = ctx->save_count;
                                    hdr = ctx->save_hdr;
                                    v0 = ctx->save_v0;
                                    v1 = ctx->save_v1;
                                    v2 = ctx->save_v2;
                                } else {
                                    pkt[0] = 0x08000000;
                                    ADD_PRIM(ot_e, pkt);
                                    GTE_SWC2_V(12, pkt[8]);
                                    GTE_SWC2_V(13, pkt[2]);
                                    GTE_SWC2_V(14, pkt[6]);
                                    GTE_SWC2_V(20, pkt[3]);
                                    GTE_SWC2_V(21, pkt[7]);
                                    GTE_SWC2_V(22, pkt[5]);
                                    pkt += 9;
                                }
                            }
                        }
                    }
                L_g4_skip:
                    poly += 24;
                } while (count != 0);
            }
            mesh = ctx->mesh;
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    /* 5. POLY_FT3 */
    {
        register int count __asm__("$25");
        register unsigned char *poly __asm__("$10");
        count = mesh->n_ft3;
        poly = ctx->poly_ptr;
        if (count != 0) {
            register unsigned int *pkt __asm__("$9");
            register unsigned int hdr __asm__("$14");
            register unsigned char *verts __asm__("$3");
            register unsigned char *v0 __asm__("$19");
            register unsigned char *v1 __asm__("$18");
            register unsigned char *v2 __asm__("$17");
            pkt = ctx->pkt;
            hdr = *(unsigned int *)poly;
            verts = ctx->verts;
            { register unsigned int _i __asm__("$2"); _i = (hdr & 0x3ff) << 3; v0 = verts + _i; }
            { register unsigned int _i __asm__("$2"); _i = (hdr >> 7) & 0x1ff8; v1 = verts + _i; }
            { register unsigned int _i __asm__("$2"); _i = (hdr >> 17) & 0x1ff8; v2 = verts + _i; }
            __asm__ ("" : "=r"(count) : "0"(count));
            if (count != 0) {
                do {
                    register int flg __asm__("$13");
                    register int minz __asm__("$8");
                    register int maxz __asm__("$12");
                    register int sz2 __asm__("$4");
                    register int sz3 __asm__("$5");
                    register int cull __asm__("$4");
                    register int opz_abs __asm__("$24");
                    register int ot_bias __asm__("$15");
                    register int near_z __asm__("$11");
                    register int hdr_sh __asm__("$20");
                    register unsigned int cur_hdr __asm__("$6");
                    register unsigned int w1 __asm__("$7");
                    register unsigned int nofog __asm__("$21");
                    register unsigned int *ot_e __asm__("$11");
                    GTE_LOAD_V012(v2, v1, v0);
                    count--;
                    cur_hdr = hdr;
                    GTE_RTPT();
                    hdr = *(unsigned int *)(poly + 24);
                    w1 = *(unsigned int *)(poly + 4);
                    {
                        register unsigned int _i __asm__("$2");
                        _i = (hdr & 0x3ff) << 3;
                        __asm__ volatile ("" : "=r"(_i) : "0"(_i));
                        hdr_sh = (int)(cur_hdr << 1);
                        verts = ctx->verts;
                        near_z = ctx->near_z;
                        v0 = verts + _i;
                        _i = (hdr >> 7) & 0x1ff8;
                        v1 = verts + _i;
                        _i = (hdr >> 17) & 0x1ff8;
                        v2 = verts + _i;
                    }
                    __asm__ volatile ("cfc2 %0, $31" : "=r"(flg));
                    GTE_MFC2(17, minz);
                    GTE_MFC2(18, sz2);
                    GTE_MFC2(19, sz3);
                    { register int _s __asm__("$2"); _s = hdr_sh >> 31; ot_bias = _s & 0x60; }
                    GTE_NCLIP();
                    COURSE_TRI_MINMAX_Z(minz, maxz, sz2, sz3);
                    nofog = w1 & 0x400;
                    GTE_MFC2(24, opz_abs);
                    {
                        register int _lt __asm__("$2");
                        _lt = maxz < near_z;
                        GTE_SWC2(12, *(int *)&ctx->subdiv_v[2].sx);
                        if (!_lt) {
                            cull = opz_abs & (int)cur_hdr;
                            if (flg < 0) {
                                cull = 0;
                                if ((int)cur_hdr < 0) {
                                    __asm__ volatile (
                                        "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                        "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                        "swc2 $4, %4\n\tswc2 $5, %5"
                                        : "=m"(*(int *)&ctx->subdiv_v[2].pos.vx), "=m"(*(int *)&ctx->subdiv_v[2].pos.vz),
                                          "=m"(*(int *)&ctx->subdiv_v[1].pos.vx), "=m"(*(int *)&ctx->subdiv_v[1].pos.vz),
                                          "=m"(*(int *)&ctx->subdiv_v[0].pos.vx), "=m"(*(int *)&ctx->subdiv_v[0].pos.vz));
                                    COURSE_CLIP_BACKFACE_TEST(ctx, &ctx->subdiv_v[1].pos, &ctx->subdiv_v[0].pos, &ctx->subdiv_v[2].pos, cull);
                                }
                            }
                            GTE_SWC2(13, *(int *)&ctx->subdiv_v[1].sx);
                            if (cull >= 0) {
                                register int z __asm__("$4");
                                register int fog __asm__("$2");
                                register int sh __asm__("$2");
                                sh = ctx->pos_shift;
                                z = maxz << sh;
                                if (hdr_sh >= 0) z = minz << sh;
                                z >>= 13;
                                {
                                    register int _lt4k __asm__("$2");
                                    _lt4k = z < 4096;
                                    GTE_SWC2(14, *(int *)&ctx->subdiv_v[0].sx);
                                    if (!_lt4k) z = 4095;
                                }
                                fog = 0;
                                if (nofog == 0) {
                                    register unsigned short *flut __asm__("$3");
                                    register unsigned int _fi __asm__("$2");
                                    flut = ctx->fog_lut;
                                    _fi = z << 1;
                                    fog = *(unsigned short *)(_fi + (unsigned int)flut);
                                }
                                __asm__ volatile (
                                    ".set noreorder\n\t"
                                    "lwc2 $6, 8(%0)\n\t"
                                    "mtc2 %1, $8\n\t"
                                    ".set reorder"
                                    : : "r"(poly), "r"(fog));
                                {
                                    register unsigned int *ot __asm__("$3");
                                    ot = ctx->ot;
                                    __asm__ volatile ("" : "=r"(ot) : "0"(ot));
                                    ot_bias += z;
                                    __asm__ volatile ("nop; nop; c2 0x780010");
                                    {
                                        register unsigned int _o __asm__("$2");
                                        _o = ot_bias << 2;
                                        ot_e = (unsigned int *)((unsigned char *)ot + _o);
                                    }
                                    if (opz_abs < 0) opz_abs = -opz_abs;
                                }
                                COURSE_BBOX3_CHECK_FT3(ctx->subdiv_v[0].sx, ctx->subdiv_v[1].sx, ctx->subdiv_v[2].sx,
                                            ctx->subdiv_v[0].sy, ctx->subdiv_v[1].sy, ctx->subdiv_v[2].sy,
                                            flg, opz_abs, goto L_ft3_skip);
                                {
                                    register unsigned int uv0 __asm__("$4");
                                    register unsigned int uv1 __asm__("$5");
                                    register unsigned int uv2 __asm__("$6");
                                    uv0 = *(unsigned int *)(poly + 12);
                                    uv1 = *(unsigned int *)(poly + 16);
                                    uv2 = *(unsigned int *)(poly + 20);
                                    if (flg < 0) {
                                        {
                                            register int md5 __asm__("$2");
                                            md5 = 5;
                                            ctx->subdiv_max_depth = md5;
                                        }
                                        __asm__ volatile ("" : : : "memory");
                                        {
                                            register int th __asm__("$2");
                                            th = 1152;
                                            __asm__ volatile ("" : "=r"(th) : "0"(th) : "memory");
                                            ctx->poly_ptr = poly;
                                            ctx->save_count = count;
                                            ctx->save_hdr = hdr;
                                            ctx->save_v0 = v0;
                                            ctx->save_v1 = v1;
                                            ctx->save_v2 = v2;
                                            ctx->clip_ot = ot_e;
                                            ctx->clip_pkt = pkt;
                                            ctx->u184.subdiv_thresh = th;
                                        }
                                        ctx->clip_tex = uv1;
                                        __asm__ volatile ("swl %0, 165(%1)" : : "r"(uv0), "r"(ctx) : "memory");
                                        *(unsigned short *)&ctx->subdiv_v[0].u = uv0;
                                        *(unsigned short *)&ctx->subdiv_v[1].u = uv1;
                                        *(unsigned short *)&ctx->subdiv_v[2].u = uv2;
                                        GTE_SWC2_V(22, ctx->clip_rgb);
                                        __asm__ volatile (
                                            "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                            "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                            "swc2 $4, %4\n\tswc2 $5, %5"
                                            : "=m"(*(int *)&ctx->subdiv_v[2].pos.vx), "=m"(*(int *)&ctx->subdiv_v[2].pos.vz),
                                              "=m"(*(int *)&ctx->subdiv_v[1].pos.vx), "=m"(*(int *)&ctx->subdiv_v[1].pos.vz),
                                              "=m"(*(int *)&ctx->subdiv_v[0].pos.vx), "=m"(*(int *)&ctx->subdiv_v[0].pos.vz));
                                        {
                                            register SubdivVert *vpool __asm__("$9");
                                            register int depth __asm__("$14");
                                            register SubdivVert **pstack __asm__("$12");
                                            register int and_flags __asm__("$7");
                                            register int max_z __asm__("$8");
                                            register int min_z __asm__("$10");
                                            register int near_z0 __asm__("$13");
                                            __asm__ volatile (
                                                "lwc2 $0, 308(%0)\n\t"
                                                "lwc2 $1, 312(%0)"
                                                : : "r"(ctx));
                                            {
                                                register int scr_w __asm__("$14");
                                                register int scr_h __asm__("$12");
                                                register int n __asm__("$6");
                                                and_flags = 0xffff;
                                                vpool = ctx->subdiv_v;
                                                __asm__ volatile ("nop; nop; c2 0x180001");
                                                max_z = 0;
                                                min_z = 0;
                                                near_z0 = ctx->near_z;
                                                scr_w = ctx->scr_w;
                                                scr_h = ctx->scr_h;
                                                {
                                                    register void *p __asm__("$3");
                                                    register unsigned int crgb __asm__("$2");
                                                    p = ctx->clip_pkt;
                                                    __asm__ volatile ("" : "=r"(p) : "0"(p));
                                                    {
                                                        register SubdivVert *sv __asm__("$2");
                                                        sv = vpool + 1;
                                                        ctx->subdiv_stk[1] = sv;
                                                        sv = vpool + 2;
                                                        ctx->subdiv_stk[2] = sv;
                                                    }
                                                    __asm__ volatile ("" : : : "memory");
                                                    crgb = ctx->clip_rgb;
                                                    n = 3;
                                                    ctx->subdiv_stk[0] = vpool;
                                                    __asm__ volatile ("" : : : "memory");
                                                    ctx->subdiv_last = p;
                                                    ctx->clip_pkt_out = p;
                                                    ctx->subdiv_rgb = crgb | 0x08000000;
                                                }
                                                do {
                                                    register int sflg __asm__("$11");
                                                    register int ir3 __asm__("$5");
                                                    register int sx __asm__("$2");
                                                    register int sy __asm__("$4");
                                                    int f, c;
                                                    __asm__ volatile ("cfc2 %0, $31" : "=r"(sflg));
                                                    __asm__ volatile ("mfc2 %0, $11" : "=r"(ir3));
                                                    GTE_SWC2_V(14, *(int *)&vpool->sx);
                                                    __asm__ volatile (
                                                        "lwc2 $0, 20(%0)\n\t"
                                                        "lwc2 $1, 24(%0)"
                                                        : : "r"(vpool));
                                                    sx = vpool->sx;
                                                    sy = vpool->sy;
                                                    __asm__ volatile ("nop; nop; c2 0x180001");
                                                    n--;
                                                    f = ir3 < near_z0;
                                                    if (sx < 0) f |= 2;
                                                    c = scr_w < sx;
                                                    f |= c << 2;
                                                    if (sy < 0) f |= 8;
                                                    c = scr_h < sy;
                                                    f |= c << 4;
                                                    if (sflg < 0) f |= 0x20;
                                                    {
                                                        register int pool_flags __asm__("$2");
                                                        register unsigned int sf_u __asm__("$3");
                                                        pool_flags = f;
                                                        vpool->flags = pool_flags;
                                                        sf_u = (unsigned short)pool_flags;
                                                        __asm__ volatile ("" : "=r"(sf_u) : "0"(sf_u));
                                                        {
                                                            register int c1r __asm__("$2");
                                                            c1r = ir3 < min_z;
                                                            if (c1r) min_z = ir3;
                                                            {
                                                                register int c2r __asm__("$2");
                                                                c2r = max_z < ir3;
                                                                and_flags &= sf_u;
                                                                if (c2r) max_z = ir3;
                                                            }
                                                        }
                                                    }
                                                    vpool++;
                                                } while (n != 0);
                                            }
                                            {
                                                register int max_d __asm__("$6");
                                                register int chk __asm__("$2");
                                                max_d = ctx->subdiv_max_depth;
                                                depth = 0;
                                                chk = and_flags & 0x1f;
                                                if (chk == 0) {
                                                    chk = max_z - min_z;
                                                    chk >>= (max_d + 1);
                                                    chk = max_z - chk;
                                                    if (chk >= near_z0) {
                                                        pstack = ctx->subdiv_stk;
                                                    L_subdiv:
                                                        {
                                                            register SubdivVert *a __asm__("$6");
                                                            register SubdivVert *b __asm__("$7");
                                                            register SubdivVert *c __asm__("$8");
                                                            register int va __asm__("$5");
                                                            register int vb __asm__("$3");
                                                            register int vc __asm__("$4");
                                                            register int m0 __asm__("$2");
                                                            register int m1 __asm__("$3");
                                                            register int m2 __asm__("$4");
                                                            register int scr_w __asm__("$11");
                                                            register int scr_h __asm__("$10");
                                                            register int near_z2 __asm__("$8");
                                                            register int n __asm__("$6");
                                                            a = pstack[0];
                                                            b = pstack[1];
                                                            c = pstack[2];
                                                            va = a->pos.vx; vb = b->pos.vx; vc = c->pos.vx;
                                                            m0 = (va + vb) >> 1; m1 = (vb + vc) >> 1; m2 = (vc + va) >> 1;
                                                            vpool[0].pos.vx = m0; vpool[1].pos.vx = m1; vpool[2].pos.vx = m2;
                                                            va = a->pos.vy; vb = b->pos.vy; vc = c->pos.vy;
                                                            m0 = (va + vb) >> 1; m1 = (vb + vc) >> 1; m2 = (vc + va) >> 1;
                                                            vpool[0].pos.vy = m0; vpool[1].pos.vy = m1; vpool[2].pos.vy = m2;
                                                            va = a->pos.vz; vb = b->pos.vz; vc = c->pos.vz;
                                                            m0 = (va + vb) >> 1; m1 = (vb + vc) >> 1; m2 = (vc + va) >> 1;
                                                            vpool[0].pos.vz = m0; vpool[1].pos.vz = m1; vpool[2].pos.vz = m2;
                                                            __asm__ volatile (
                                                                "lwc2 $0, 4(%0)\n\t"
                                                                "lwc2 $1, 8(%0)"
                                                                : : "r"(vpool));
                                                            scr_w = ctx->scr_w;
                                                            scr_h = ctx->scr_h;
                                                            __asm__ volatile ("nop; nop; c2 0x180001");
                                                            va = a->u; vb = b->u; vc = c->u;
                                                            m0 = (va + vb) >> 1; m1 = (vb + vc) >> 1; m2 = (vc + va) >> 1;
                                                            vpool[0].u = m0; vpool[1].u = m1; vpool[2].u = m2;
                                                            va = a->v; vb = b->v; vc = c->v;
                                                            m0 = (va + vb) >> 1; m1 = (vb + vc) >> 1; m2 = (vc + va) >> 1;
                                                            vpool[0].v = m0; vpool[1].v = m1; vpool[2].v = m2;
                                                            near_z2 = ctx->near_z;
                                                            n = 3;
                                                            do {
                                                                register int sflg __asm__("$7");
                                                                int sz, sx, sy, f, cmp;
                                                                __asm__ volatile ("cfc2 %0, $31" : "=r"(sflg));
                                                                __asm__ volatile ("mfc2 %0, $19" : "=r"(sz));
                                                                GTE_SWC2_V(14, *(int *)&vpool->sx);
                                                                __asm__ volatile (
                                                                    "lwc2 $0, 20(%0)\n\t"
                                                                    "lwc2 $1, 24(%0)"
                                                                    : : "r"(vpool));
                                                                sx = vpool->sx;
                                                                sy = vpool->sy;
                                                                __asm__ volatile ("nop; nop; c2 0x180001");
                                                                n--;
                                                                f = sz < near_z2;
                                                                if (sx < 0) f |= 2;
                                                                cmp = scr_w < sx;
                                                                f |= cmp << 2;
                                                                if (sy < 0) f |= 8;
                                                                cmp = scr_h < sy;
                                                                f |= cmp << 4;
                                                                if (sflg < 0) f |= 0x20;
                                                                vpool->flags = f;
                                                                vpool++;
                                                            } while (n != 0);
                                                            vpool -= 3;
                                                        }
                                                        {
                                                            register unsigned char *spkt __asm__("$5");
                                                            register int ft3_words __asm__("$24");
                                                            register unsigned int rgb __asm__("$15");
                                                            register unsigned int clut_hi __asm__("$13");
                                                            register unsigned int tpage_hi __asm__("$11");
                                                            register int i __asm__("$10");
                                                            register int prev __asm__("$3");
                                                            spkt = (unsigned char *)ctx->clip_pkt_out;
                                                            __asm__ volatile ("" : "=r"(spkt) : "0"(spkt));
                                                            ft3_words = 7;
                                                            rgb = ctx->clip_rgb;
                                                            __asm__ volatile ("lwl %0, 165(%1)" : "=r"(clut_hi) : "r"(ctx));
                                                            tpage_hi = ctx->clip_tex;
                                                            __asm__ volatile ("" : "=r"(tpage_hi) : "0"(tpage_hi));
                                                            i = 2;
                                                            prev = 1;
                                                            do {
                                                                register SubdivVert *va __asm__("$8");
                                                                register SubdivVert *vb __asm__("$7");
                                                                register SubdivVert *vc __asm__("$6");
                                                                va = pstack[i];
                                                                if (prev < 0) prev = 2;
                                                                {
                                                                    register unsigned int off __asm__("$2");
                                                                    off = prev << 4;
                                                                    vb = (SubdivVert *)((unsigned char *)vpool + off);
                                                                    __asm__ volatile ("" : "=r"(vb) : "0"(vb));
                                                                    off = prev << 2;
                                                                    vc = *(SubdivVert **)(off + (unsigned int)pstack);
                                                                }
                                                                i--;
                                                                if (((va->flags | vb->flags | vc->flags) & 0x20) == 0) {
                                                                    int sopz;
                                                                    unsigned int sub_uv_tail;
                                                                    __asm__ volatile (
                                                                        "lwc2 $12, 12(%0)\n\t"
                                                                        "lwc2 $13, 12(%1)\n\t"
                                                                        "lwc2 $14, 12(%2)"
                                                                        : : "r"(va), "r"(vb), "r"(vc));
                                                                    spkt[3] = ft3_words;
                                                                    __asm__ volatile ("lwr %0, 2(%1)" : "=r"(sub_uv_tail) : "r"(vc));
                                                                    __asm__ volatile ("nop; nop; c2 0x1400006");
                                                                    __asm__ volatile ("lwr %0, 2(%2)" : "=r"(clut_hi) : "0"(clut_hi), "r"(va));
                                                                    *(unsigned int *)(spkt + 28) = sub_uv_tail;
                                                                    __asm__ volatile ("lwr %0, 2(%2)" : "=r"(tpage_hi) : "0"(tpage_hi), "r"(vb));
                                                                    *(unsigned int *)(spkt + 12) = clut_hi;
                                                                    *(unsigned int *)(spkt + 20) = tpage_hi;
                                                                    {
                                                                        unsigned char *nxt_pkt = spkt + 32;
                                                                        unsigned int nxt = (unsigned int)nxt_pkt << 8;
                                                                        __asm__ volatile ("swl %0, 2(%1)" : : "r"(nxt), "r"(spkt) : "memory");
                                                                        __asm__ volatile ("mfc2 %0, $24" : "=r"(sopz));
                                                                        GTE_SWC2(12, *(int *)(spkt + 8));
                                                                        GTE_SWC2(13, *(int *)(spkt + 16));
                                                                        if (sopz != 0) {
                                                                            GTE_SWC2(14, *(int *)(spkt + 24));
                                                                            *(unsigned int *)(spkt + 4) = rgb;
                                                                            ctx->subdiv_last = spkt;
                                                                            spkt = nxt_pkt;
                                                                        }
                                                                    }
                                                                }
                                                                prev = i - 1;
                                                            } while (i >= 0);
                                                            ctx->clip_pkt_out = spkt;
                                                        }
                                                        {
                                                            register int child __asm__("$6");
                                                            register int prev __asm__("$3");
                                                            child = 3;
                                                            goto L_next_child;
                                                        L_child_loop:
                                                            {
                                                                register SubdivVert *t0 __asm__("$8");
                                                                register SubdivVert *t3 __asm__("$11");
                                                                register SubdivVert *t2 __asm__("$10");
                                                                register int f0 __asm__("$5");
                                                                register int f1 __asm__("$3");
                                                                register int f2 __asm__("$4");
                                                                if (child == 3) {
                                                                    t0 = &vpool[0];
                                                                    t3 = &vpool[1];
                                                                    t2 = &vpool[2];
                                                                } else {
                                                                    register unsigned int off __asm__("$2");
                                                                    off = child << 2;
                                                                    t0 = *(SubdivVert **)(off + (unsigned int)pstack);
                                                                    off = child << 4;
                                                                    t3 = (SubdivVert *)((unsigned char *)vpool + off);
                                                                    if (prev < 0) prev = 2;
                                                                    off = prev << 4;
                                                                    t2 = (SubdivVert *)((unsigned char *)vpool + off);
                                                                }
                                                                f0 = (unsigned short)t0->flags;
                                                                __asm__ volatile ("" : "=r"(f0) : "0"(f0));
                                                                f1 = (unsigned short)t3->flags;
                                                                f2 = (unsigned short)t2->flags;
                                                                child--;
                                                                if (((f2 & (f0 & f1)) & 0x1f) == 0) {
                                                                    register int md __asm__("$7");
                                                                    register int any_ovf __asm__("$2");
                                                                    register int can_sub __asm__("$7");
                                                                    md = ctx->subdiv_max_depth;
                                                                    any_ovf = f0 | f1;
                                                                    can_sub = depth < md;
                                                                    any_ovf = (f2 | any_ovf) & 0x20;
                                                                    __asm__ ("" : "=r"(can_sub) : "0"(can_sub));
                                                                    if (any_ovf != 0) {
                                                                        pstack[3] = t0;
                                                                        if (can_sub) {
                                                                        L_push:
                                                                            pstack += 3;
                                                                            vpool += 3;
                                                                            ctx->subdiv_idx[depth++] = child;
                                                                            pstack[1] = t3;
                                                                            pstack[2] = t2;
                                                                            goto L_subdiv;
                                                                        }
                                                                    } else {
                                                                        register unsigned char *spkt __asm__("$5");
                                                                        register unsigned int sub_uv_clut __asm__("$3");
                                                                        register unsigned int sub_uv_tpage __asm__("$4");
                                                                        register unsigned int sub_uv_tail __asm__("$2");
                                                                        int sopz;
                                                                        spkt = (unsigned char *)ctx->clip_pkt_out;
                                                                        __asm__ volatile (
                                                                            "lwc2 $12, 12(%0)\n\t"
                                                                            "lwc2 $13, 12(%1)\n\t"
                                                                            "lwc2 $14, 12(%2)"
                                                                            : : "r"(t3), "r"(t0), "r"(t2));
                                                                        __asm__ volatile ("lwl %0, 165(%1)" : "=r"(sub_uv_clut) : "r"(ctx));
                                                                        sub_uv_tpage = ctx->clip_tex;
                                                                        __asm__ volatile ("nop; nop; c2 0x1400006");
                                                                        {
                                                                            register unsigned int crgb __asm__("$2");
                                                                            crgb = ctx->clip_rgb;
                                                                            __asm__ volatile ("lwr %0, 2(%2)" : "=r"(sub_uv_clut) : "0"(sub_uv_clut), "r"(t3));
                                                                            *(unsigned int *)(spkt + 4) = crgb;
                                                                        }
                                                                        __asm__ volatile ("lwr %0, 2(%2)" : "=r"(sub_uv_tpage) : "0"(sub_uv_tpage), "r"(t0));
                                                                        *(unsigned int *)(spkt + 12) = sub_uv_clut;
                                                                        __asm__ volatile ("lwr %0, 2(%1)" : "=r"(sub_uv_tail) : "r"(t2));
                                                                        *(unsigned int *)(spkt + 20) = sub_uv_tpage;
                                                                        *(unsigned int *)(spkt + 28) = sub_uv_tail;
                                                                        {
                                                                            register int thresh __asm__("$3");
                                                                            int cmp;
                                                                            __asm__ volatile ("mfc2 %0, $24" : "=r"(sopz));
                                                                            thresh = ctx->u184.subdiv_thresh;
                                                                            GTE_SWC2(12, *(int *)(spkt + 8));
                                                                            if (sopz < 0) sopz = -sopz;
                                                                            cmp = thresh < sopz;
                                                                            __asm__ ("" : "=r"(cmp) : "0"(cmp));
                                                                            pstack[3] = t0;
                                                                            if ((cmp & can_sub) != 0) {
                                                                                goto L_push;
                                                                            }
                                                                        }
                                                                        GTE_SWC2_V(13, *(int *)(spkt + 16));
                                                                        GTE_SWC2_V(14, *(int *)(spkt + 24));
                                                                        {
                                                                            register int ft3_words __asm__("$3");
                                                                            register unsigned int nxt __asm__("$2");
                                                                            ft3_words = 7;
                                                                            nxt = (unsigned int)(spkt + 32) << 8;
                                                                            spkt[3] = ft3_words;
                                                                            __asm__ volatile ("swl %0, 2(%1)" : : "r"(nxt), "r"(spkt) : "memory");
                                                                            __asm__ volatile ("" : "=r"(spkt) : "0"(spkt));
                                                                            nxt = (unsigned int)(spkt + 32);
                                                                            ctx->subdiv_last = spkt;
                                                                            ctx->clip_pkt_out = (void *)nxt;
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        L_next_child:
                                                            prev = child - 1;
                                                            if (child >= 0) goto L_child_loop;
                                                            depth--;
                                                            child = ctx->subdiv_idx[depth];
                                                            pstack -= 3;
                                                            vpool -= 3;
                                                            if (depth >= 0) goto L_next_child;
                                                        }
                                                        {
                                                            register unsigned int *sot __asm__("$4");
                                                            register unsigned char *head __asm__("$3");
                                                            register unsigned char *end __asm__("$2");
                                                            register unsigned char *last __asm__("$5");
                                                            sot = (unsigned int *)ctx->clip_ot;
                                                            head = (unsigned char *)ctx->clip_pkt;
                                                            end = (unsigned char *)ctx->clip_pkt_out;
                                                            last = (unsigned char *)ctx->subdiv_last;
                                                            if (head != end) {
                                                                register unsigned int hsh __asm__("$2");
                                                                register unsigned int ot_val __asm__("$3");
                                                                hsh = (unsigned int)head << 8;
                                                                __asm__ volatile ("lwl %0, 2(%1)" : "=r"(ot_val) : "r"(sot));
                                                                __asm__ volatile ("swl %0, 2(%1)" : : "r"(hsh), "r"(sot) : "memory");
                                                                __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_val), "r"(last) : "memory");
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                        pkt = (unsigned int *)ctx->clip_pkt_out;
                                        poly = ctx->poly_ptr;
                                        count = ctx->save_count;
                                        hdr = ctx->save_hdr;
                                        v0 = ctx->save_v0;
                                        v1 = ctx->save_v1;
                                        v2 = ctx->save_v2;
                                    } else {
                                        pkt[0] = 0x07000000;
                                        ADD_PRIM(ot_e, pkt);
                                        pkt[3] = uv0;
                                        pkt[5] = uv1;
                                        pkt[7] = uv2;
                                        GTE_SWC2_V(12, pkt[6]);
                                        GTE_SWC2_V(13, pkt[4]);
                                        GTE_SWC2_V(14, pkt[2]);
                                        GTE_SWC2_V(22, pkt[1]);
                                        pkt += 8;
                                    }
                                }
                            }
                        }
                    }
                L_ft3_skip:
                    poly += 24;
                } while (count != 0);
            }
            mesh = ctx->mesh;
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    /* 6. POLY_FT4 */
    {
        register int count __asm__("$18");
        register unsigned char *poly __asm__("$12");
        count = mesh->n_ft4;
        poly = ctx->poly_ptr;
        if (count != 0) {
            register unsigned int *pkt __asm__("$9");
            register unsigned int hdr __asm__("$14");
            register unsigned char *verts __asm__("$6");
            register unsigned char *v0 __asm__("$21");
            register unsigned char *v1 __asm__("$20");
            register unsigned char *v2 __asm__("$19");
            pkt = ctx->pkt;
            hdr = *(unsigned int *)poly;
            verts = ctx->verts;
            { register unsigned int _i __asm__("$2"); _i = (hdr & 0x3ff) << 3; v0 = verts + _i; }
            { register unsigned int _i __asm__("$2"); _i = (hdr >> 7) & 0x1ff8; v1 = verts + _i; }
            { register unsigned int _i __asm__("$2"); _i = (hdr >> 17) & 0x1ff8; v2 = verts + _i; }
            __asm__ ("" : "=r"(count) : "0"(count));
            if (count != 0) {
                do {
                    register int rtpt_flag __asm__("$17");
                    register int flg __asm__("$11");
                    register int minz __asm__("$8");
                    register int maxz __asm__("$10");
                    register int near_z __asm__("$11");
                    register int shift __asm__("$15");
                    register int hdr_sh __asm__("$25");
                    register unsigned int cur_hdr __asm__("$7");
                    register unsigned short *fog_lut __asm__("$22");
                    register unsigned int *ot_e __asm__("$8");
                    register unsigned int w1 __asm__("$3");
                    register unsigned int v3_w0 __asm__("$4");
                    register unsigned int v3_w1 __asm__("$5");
                    register int opz1 __asm__("$13");
                    register int opz2 __asm__("$24");
                    register int sz2 __asm__("$4");
                    register int sz3 __asm__("$5");
                    register int cull __asm__("$4");
                    int rtps_flag, sz4;
                    GTE_LWC2_V3_SAVE0(v1, v2, v0, *(int *)&ctx->subdiv_v[1].pos.vx, *(int *)&ctx->subdiv_v[1].pos.vz);
                    verts = ctx->verts;
                    __asm__ volatile ("" : "=r"(verts) : "0"(verts));
                    cur_hdr = hdr;
                    GTE_RTPT();
                    w1 = *(unsigned int *)(poly + 4);
                    hdr = *(unsigned int *)(poly + 24);
                    {
                        register unsigned int *v3 __asm__("$2");
                        v3 = (unsigned int *)(verts + ((w1 & 0x3ff) << 3));
                        v3_w0 = v3[0];
                        v3_w1 = v3[1];
                    }
                    GTE_SWC2_V(12, *(int *)&ctx->subdiv_v[1].sx);
                    GTE_SWC2_V(12, pkt[4]);
                    __asm__ volatile ("cfc2 %0, $31" : "=r"(rtpt_flag));
                    near_z = ctx->near_z;
                    __asm__ volatile ("" : "=r"(near_z) : "0"(near_z));
                    count--;
                    GTE_NCLIP();
                    {
                        register unsigned int _i __asm__("$2");
                        _i = (hdr & 0x3ff) << 3; v0 = verts + _i;
                        _i = (hdr >> 7) & 0x1ff8; v1 = verts + _i;
                    }
                    __asm__ volatile (
                        ".set noreorder\n\t"
                        "mtc2 %1, $0\n\t"
                        "mtc2 %2, $1\n\t"
                        "mfc2 %0, $24\n\t"
                        ".set reorder"
                        : "=r"(opz1) : "r"(v3_w0), "r"(v3_w1));
                    GTE_MFC2(17, minz);
                    GTE_MFC2(18, sz2);
                    GTE_MFC2(19, sz3);
                    hdr_sh = (int)(cur_hdr << 1);
                    nofog_spill = w1 & 0x400;
                    GTE_RTPS();
                    {
                        register unsigned int _i __asm__("$2");
                        _i = (hdr >> 17) & 0x1ff8; v2 = verts + _i;
                    }
                    COURSE_QUAD_MINMAX_Z(minz, maxz, sz2, sz3, opz1);
                    __asm__ volatile ("cfc2 %0, $31" : "=r"(rtps_flag));
                    GTE_MFC2(19, sz4);
                    shift = ctx->pos_shift;
                    fog_lut = ctx->fog_lut;
                    GTE_NCLIP();
                    {
                        register int _c __asm__("$2");
                        _c = maxz < sz4;
                        if (_c) maxz = sz4;
                        _c = sz4 < minz;
                        if (_c) minz = sz4;
                    }
                    {
                        register int _lt __asm__("$2");
                        _lt = maxz < near_z;
                        flg = rtpt_flag | rtps_flag;
                        if (!_lt) {
                            GTE_MFC2(24, opz2);
                            __asm__ ("" : : : "$2");
                            GTE_SWC2_V(12, *(int *)&ctx->subdiv_v[2].sx);
                            cull = (opz1 & opz2) & (int)cur_hdr;
                            if (flg < 0) {
                                cull = 0;
                                if ((int)cur_hdr < 0) {
                                    __asm__ volatile (
                                        "swc2 $2, %0\n\tswc2 $3, %1\n\t"
                                        "swc2 $4, %2\n\tswc2 $5, %3"
                                        : "=m"(*(int *)&ctx->subdiv_v[2].pos.vx), "=m"(*(int *)&ctx->subdiv_v[2].pos.vz),
                                          "=m"(*(int *)&ctx->subdiv_v[0].pos.vx), "=m"(*(int *)&ctx->subdiv_v[0].pos.vz));
                                    COURSE_CLIP_BACKFACE_TEST(ctx, &ctx->subdiv_v[1].pos, &ctx->subdiv_v[0].pos, &ctx->subdiv_v[2].pos, cull);
                                }
                            }
                            GTE_SWC2(13, *(int *)&ctx->subdiv_v[0].sx);
                            if (cull >= 0) {
                                register int z __asm__("$3");
                                register int fog __asm__("$2");
                                z = maxz << shift;
                                if (hdr_sh >= 0) z = minz << shift;
                                z >>= 13;
                                {
                                    register int _lt4k __asm__("$2");
                                    _lt4k = z < 4096;
                                    GTE_SWC2(14, *(int *)&ctx->subdiv_v[3].sx);
                                    if (!_lt4k) z = 4095;
                                }
                                {
                                    register int nf_val __asm__("$23");
                                    nf_val = nofog_spill;
                                    fog = 0;
                                    if (nf_val == 0) {
                                        fog = fog_lut[z];
                                    }
                                }
                                __asm__ volatile (
                                    ".set noreorder\n\t"
                                    "lwc2 $6, 8(%0)\n\t"
                                    "mtc2 %1, $8\n\t"
                                    ".set reorder"
                                    : : "r"(poly), "r"(fog));
                                {
                                    register int ot_bias __asm__("$2");
                                    register unsigned int *ot __asm__("$3");
                                    ot_bias = (hdr_sh >> 31) & 0x60;
                                    __asm__ volatile ("nop; nop; c2 0x780010");
                                    ot_bias = (ot_bias + z) << 2;
                                    ot = ctx->ot;
                                    ot_e = (unsigned int *)((unsigned char *)ot + ot_bias);
                                }
                                {
                                    register int minv __asm__("$4");
                                    register int x1 __asm__("$2");
                                    register int c1 __asm__("$3");
                                    register int x2 __asm__("$5");
                                    register int maxv __asm__("$6");
                                    register int c2 __asm__("$7");
                                    int lim, span, cap;
                                    minv = ctx->subdiv_v[0].sx; x1 = ctx->subdiv_v[1].sx; maxv = minv;
                                    c1 = x1 < minv; c2 = minv < x1;
                                    if (c1) minv = x1; x2 = ctx->subdiv_v[2].sx; if (c2) maxv = x1;
                                    c1 = x2 < minv; c2 = maxv < x2;
                                    if (c1) minv = x2; x1 = ctx->subdiv_v[3].sx; if (c2) maxv = x2;
                                    c1 = x1 < minv; c2 = maxv < x1;
                                    if (c1) minv = x1; cap = 1023; if (c2) maxv = x1;
                                    lim = ctx->scr_w;
                                    span = maxv - minv;
                                    if (opz1 < 0) opz1 = -opz1;
                                    __asm__ volatile ("" : "=r"(opz1) : "0"(opz1));
                                    if (maxv <= 0) goto L_ft4_skip;
                                    {
                                        register int _ltw __asm__("$2");
                                        _ltw = minv < lim;
                                        if (!_ltw) goto L_ft4_skip;
                                    }
                                    { register int _d __asm__("$2"); _d = cap - span; flg |= _d; }
                                }
                                {
                                    register int minv __asm__("$2");
                                    register int x1 __asm__("$3");
                                    register int c1 __asm__("$4");
                                    register int x2 __asm__("$5");
                                    register int maxv __asm__("$6");
                                    register int c2 __asm__("$7");
                                    register int lim __asm__("$3");
                                    register int span __asm__("$4");
                                    int cap;
                                    minv = ctx->subdiv_v[0].sy; x1 = ctx->subdiv_v[1].sy; maxv = minv;
                                    c1 = x1 < minv; c2 = minv < x1;
                                    if (c1) minv = x1; x2 = ctx->subdiv_v[2].sy; if (c2) maxv = x1;
                                    c1 = x2 < minv; c2 = maxv < x2;
                                    if (c1) minv = x2; x1 = ctx->subdiv_v[3].sy; if (c2) maxv = x2;
                                    c1 = x1 < minv; c2 = maxv < x1;
                                    if (c1) minv = x1; cap = 511; if (c2) maxv = x1;
                                    lim = ctx->scr_h;
                                    span = maxv - minv;
                                    if (opz2 < 0) opz2 = -opz2;
                                    __asm__ volatile ("" : "=r"(opz2) : "0"(opz2));
                                    if (maxv <= 0) goto L_ft4_skip;
                                    {
                                        register int _lth __asm__("$2");
                                        _lth = minv < lim;
                                        if (!_lth) goto L_ft4_skip;
                                    }
                                    {
                                        register int _sum __asm__("$2");
                                        _sum = opz1 + opz2;
                                        if (_sum >= 2048) flg = -1;
                                    }
                                    {
                                        register int _d __asm__("$2");
                                        _d = cap - span;
                                        flg |= _d;
                                    }
                                }
                                {
                                    register unsigned int uv0 __asm__("$6");
                                    register unsigned int uv1 __asm__("$5");
                                    register unsigned int uv2 __asm__("$4");
                                    uv0 = *(unsigned int *)(poly + 12);
                                    uv1 = *(unsigned int *)(poly + 16);
                                    uv2 = *(unsigned int *)(poly + 20);
                                    if (flg < 0) {
                                        {
                                            register int md5 __asm__("$2");
                                            md5 = 5;
                                            ctx->subdiv_max_depth = md5;
                                        }
                                        __asm__ volatile ("" : : : "memory");
                                        {
                                            register int th __asm__("$2");
                                            th = 2048;
                                            __asm__ volatile ("" : "=r"(th) : "0"(th) : "memory");
                                            ctx->poly_ptr = poly;
                                            ctx->save_count = count;
                                            ctx->save_hdr = hdr;
                                            ctx->save_v0 = v0;
                                            ctx->save_v1 = v1;
                                            ctx->save_v2 = v2;
                                            ctx->clip_ot = ot_e;
                                            ctx->clip_pkt = pkt;
                                            ctx->u184.subdiv_thresh = th;
                                        }
                                        *(unsigned short *)&ctx->subdiv_v[0].u = uv0;
                                        *(unsigned short *)&ctx->subdiv_v[1].u = uv1;
                                        *(unsigned short *)&ctx->subdiv_v[2].u = uv2;
                                        __asm__ volatile ("swl %0, 355(%1)" : : "r"(uv2), "r"(ctx) : "memory");
                                        GTE_SWC2_V(22, ctx->clip_rgb);
                                        ctx->clip_tex = uv1;
                                        __asm__ volatile ("swl %0, 165(%1)" : : "r"(uv0), "r"(ctx) : "memory");
                                        __asm__ volatile (
                                            "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                            "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                            "swc2 $4, %4\n\tswc2 $5, %5"
                                            : "=m"(*(int *)&ctx->subdiv_v[3].pos.vx), "=m"(*(int *)&ctx->subdiv_v[3].pos.vz),
                                              "=m"(*(int *)&ctx->subdiv_v[2].pos.vx), "=m"(*(int *)&ctx->subdiv_v[2].pos.vz),
                                              "=m"(*(int *)&ctx->subdiv_v[0].pos.vx), "=m"(*(int *)&ctx->subdiv_v[0].pos.vz));
                                        {
                                            register SubdivVert *vpool __asm__("$11");
                                            register int depth __asm__("$15");
                                            register SubdivVert **pstack __asm__("$12");
                                            register int and_flags __asm__("$7");
                                            register int max_z __asm__("$8");
                                            register int min_z __asm__("$10");
                                            register int near_z0 __asm__("$13");
                                            __asm__ volatile (
                                                "lwc2 $0, 308(%0)\n\t"
                                                "lwc2 $1, 312(%0)"
                                                : : "r"(ctx));
                                            {
                                                register int scr_w __asm__("$14");
                                                register int scr_h __asm__("$12");
                                                register int n __asm__("$6");
                                                and_flags = 0xffff;
                                                vpool = ctx->subdiv_v;
                                                __asm__ volatile ("nop; nop; c2 0x180001");
                                                {
                                                    register unsigned int mask __asm__("$5");
                                                    register unsigned int srgb __asm__("$3");
                                                    register void *p __asm__("$4");
                                                    mask = 0xf7ffffff;
                                                    __asm__ volatile ("" : "=r"(mask) : "0"(mask));
                                                    max_z = 0;
                                                    min_z = 0;
                                                    n = 4;
                                                    __asm__ volatile ("" : "=r"(n) : "0"(n));
                                                    near_z0 = ctx->near_z;
                                                    scr_w = ctx->scr_w;
                                                    scr_h = ctx->scr_h;
                                                    p = ctx->clip_pkt;
                                                    srgb = ctx->clip_rgb;
                                                    __asm__ volatile ("" : "=r"(p), "=r"(srgb) : "0"(p), "1"(srgb));
                                                    {
                                                        register SubdivVert *sv __asm__("$2");
                                                        sv = vpool + 1;
                                                        ctx->subdiv_stk[1] = sv;
                                                        sv = vpool + 2;
                                                        ctx->subdiv_stk[2] = sv;
                                                    }
                                                    {
                                                        register SubdivVert *sv3 __asm__("$2");
                                                        sv3 = vpool + 3;
                                                        __asm__ volatile ("" : "=r"(sv3) : "0"(sv3));
                                                        ctx->subdiv_stk[0] = vpool;
                                                        ctx->subdiv_stk[3] = sv3;
                                                    }
                                                    __asm__ volatile ("" : : : "memory");
                                                    srgb &= mask;
                                                    ctx->subdiv_last = p;
                                                    ctx->clip_pkt_out = p;
                                                    ctx->subdiv_rgb = srgb;
                                                }
                                                do {
                                                    register int sflg __asm__("$9");
                                                    register int ir3 __asm__("$5");
                                                    register int sx __asm__("$2");
                                                    register int sy __asm__("$4");
                                                    int f, c;
                                                    __asm__ volatile ("cfc2 %0, $31" : "=r"(sflg));
                                                    GTE_SWC2_V(14, *(int *)&vpool->sx);
                                                    __asm__ volatile ("mfc2 %0, $11" : "=r"(ir3));
                                                    __asm__ volatile (
                                                        "lwc2 $0, 20(%0)\n\t"
                                                        "lwc2 $1, 24(%0)"
                                                        : : "r"(vpool));
                                                    sx = vpool->sx;
                                                    sy = vpool->sy;
                                                    __asm__ volatile ("nop; nop; c2 0x180001");
                                                    n--;
                                                    f = ir3 < near_z0;
                                                    if (sx < 0) f |= 2;
                                                    c = scr_w < sx;
                                                    f |= c << 2;
                                                    if (sy < 0) f |= 8;
                                                    c = scr_h < sy;
                                                    f |= c << 4;
                                                    if (sflg < 0) f |= 0x20;
                                                    {
                                                        register int pool_flags __asm__("$2");
                                                        register unsigned int sf_u __asm__("$3");
                                                        pool_flags = f;
                                                        vpool->flags = pool_flags;
                                                        sf_u = (unsigned short)pool_flags;
                                                        __asm__ volatile ("" : "=r"(sf_u) : "0"(sf_u));
                                                        {
                                                            register int c1r __asm__("$2");
                                                            c1r = ir3 < min_z;
                                                            if (c1r) min_z = ir3;
                                                            {
                                                                register int c2r __asm__("$2");
                                                                c2r = max_z < ir3;
                                                                and_flags &= sf_u;
                                                                if (c2r) max_z = ir3;
                                                            }
                                                        }
                                                    }
                                                    vpool++;
                                                } while (n != 0);
                                            }
                                            {
                                                register int max_d __asm__("$6");
                                                register int chk __asm__("$2");
                                                max_d = ctx->subdiv_max_depth;
                                                depth = 0;
                                                chk = and_flags & 0x1f;
                                                if (chk == 0) {
                                                    chk = max_z - min_z;
                                                    chk >>= (max_d + 1);
                                                    chk = max_z - chk;
                                                    if (chk >= near_z0) {
                                                        pstack = ctx->subdiv_stk;
                                                    L_subdiv4:
                                                        {
                                                            register SubdivVert *b __asm__("$9");
                                                            register SubdivVert *c __asm__("$10");
                                                            register SubdivVert *a __asm__("$7");
                                                            register SubdivVert *d __asm__("$8");
                                                            register int vb __asm__("$6");
                                                            register int vc __asm__("$5");
                                                            register int va __asm__("$3");
                                                            register int vd __asm__("$4");
                                                            register int scr_w __asm__("$14");
                                                            register int scr_h __asm__("$13");
                                                            register int near_z2 __asm__("$7");
                                                            register int n __asm__("$9");
                                                            b = pstack[1];
                                                            c = pstack[2];
                                                            a = pstack[0];
                                                            d = pstack[3];
                                                            vb = b->pos.vx; vc = c->pos.vx; va = a->pos.vx; vd = d->pos.vx;
                                                            vpool[2].pos.vx = (vb + vc) >> 1;
                                                            vpool[4].pos.vx = (vd + va) >> 1;
                                                            vpool[1].pos.vx = (va + vb) >> 1;
                                                            vpool[3].pos.vx = (vc + vd) >> 1;
                                                            vpool[0].pos.vx = (va + vb + vc + vd) >> 2;
                                                            vb = b->pos.vy; vc = c->pos.vy; va = a->pos.vy; vd = d->pos.vy;
                                                            vpool[2].pos.vy = (vb + vc) >> 1;
                                                            vpool[4].pos.vy = (vd + va) >> 1;
                                                            vpool[1].pos.vy = (va + vb) >> 1;
                                                            vpool[3].pos.vy = (vc + vd) >> 1;
                                                            vpool[0].pos.vy = (va + vb + vc + vd) >> 2;
                                                            vb = b->pos.vz; vc = c->pos.vz; va = a->pos.vz; vd = d->pos.vz;
                                                            vpool[2].pos.vz = (vb + vc) >> 1;
                                                            vpool[4].pos.vz = (vd + va) >> 1;
                                                            vpool[1].pos.vz = (va + vb) >> 1;
                                                            vpool[3].pos.vz = (vc + vd) >> 1;
                                                            vpool[0].pos.vz = (va + vb + vc + vd) >> 2;
                                                            __asm__ volatile (
                                                                "lwc2 $0, 4(%0)\n\t"
                                                                "lwc2 $1, 8(%0)"
                                                                : : "r"(vpool));
                                                            scr_w = ctx->scr_w;
                                                            scr_h = ctx->scr_h;
                                                            __asm__ volatile ("nop; nop; c2 0x180001");
                                                            vb = b->u; vc = c->u; va = a->u; vd = d->u;
                                                            vpool[2].u = (vb + vc) >> 1;
                                                            vpool[4].u = (vd + va) >> 1;
                                                            vpool[1].u = (va + vb) >> 1;
                                                            vpool[3].u = (vc + vd) >> 1;
                                                            vpool[0].u = (va + vb + vc + vd) >> 2;
                                                            vb = b->v; n = 5; vc = c->v; va = a->v; vd = d->v;
                                                            vpool[2].v = (vb + vc) >> 1;
                                                            vpool[4].v = (vd + va) >> 1;
                                                            vpool[1].v = (va + vb) >> 1;
                                                            vpool[3].v = (vc + vd) >> 1;
                                                            vpool[0].v = (va + vb + vc + vd) >> 2;
                                                            near_z2 = ctx->near_z;
                                                            do {
                                                                register int sflg __asm__("$6");
                                                                int sz, sx, sy, f, cmp;
                                                                __asm__ volatile ("cfc2 %0, $31" : "=r"(sflg));
                                                                GTE_SWC2_V(14, *(int *)&vpool->sx);
                                                                __asm__ volatile ("mfc2 %0, $11" : "=r"(sz));
                                                                __asm__ volatile (
                                                                    "lwc2 $0, 20(%0)\n\t"
                                                                    "lwc2 $1, 24(%0)"
                                                                    : : "r"(vpool));
                                                                sx = vpool->sx;
                                                                sy = vpool->sy;
                                                                __asm__ volatile ("nop; nop; c2 0x180001");
                                                                n--;
                                                                f = sz < near_z2;
                                                                if (sx < 0) f |= 2;
                                                                cmp = scr_w < sx;
                                                                f |= cmp << 2;
                                                                if (sy < 0) f |= 8;
                                                                cmp = scr_h < sy;
                                                                f |= cmp << 4;
                                                                if (sflg < 0) f |= 0x20;
                                                                vpool->flags = f;
                                                                vpool++;
                                                            } while (n != 0);
                                                            vpool -= 5;
                                                        }
                                                        {
                                                            register unsigned char *spkt __asm__("$5");
                                                            register unsigned int clut_hi __asm__("$13");
                                                            register unsigned int tpage_hi __asm__("$10");
                                                            register int i __asm__("$9");
                                                            spkt = (unsigned char *)ctx->clip_pkt_out;
                                                            __asm__ volatile ("lwl %0, 165(%1)" : "=r"(clut_hi) : "r"(ctx));
                                                            tpage_hi = ctx->clip_tex;
                                                            __asm__ volatile ("" : "=r"(tpage_hi) : "0"(tpage_hi));
                                                            i = 3;
                                                            do {
                                                                register SubdivVert *vb __asm__("$6");
                                                                register SubdivVert *va __asm__("$7");
                                                                register SubdivVert *vc __asm__("$8");
                                                                vb = pstack[1];
                                                                va = pstack[0];
                                                                vc = &vpool[1];
                                                                if (i == 0) vb = pstack[-3];
                                                                i--;
                                                                if (((va->flags | vb->flags | vc->flags) & 0x20) == 0) {
                                                                    int sopz;
                                                                    unsigned int sub_uv_tail;
                                                                    register int ft3_words __asm__("$4");
                                                                    register unsigned char *nxt_pkt __asm__("$3");
                                                                    register unsigned int srgb __asm__("$2");
                                                                    __asm__ volatile (
                                                                        "lwc2 $12, 12(%0)\n\t"
                                                                        "lwc2 $13, 12(%1)\n\t"
                                                                        "lwc2 $14, 12(%2)"
                                                                        : : "r"(va), "r"(vb), "r"(vc));
                                                                    ft3_words = 7;
                                                                    nxt_pkt = spkt + 32;
                                                                    __asm__ volatile ("" : "=r"(ft3_words), "=r"(nxt_pkt) : "0"(ft3_words), "1"(nxt_pkt));
                                                                    __asm__ volatile ("nop; nop; c2 0x1400006");
                                                                    srgb = ctx->subdiv_rgb;
                                                                    __asm__ volatile ("lwr %0, 2(%2)" : "=r"(clut_hi) : "0"(clut_hi), "r"(va));
                                                                    *(unsigned int *)(spkt + 4) = srgb;
                                                                    __asm__ volatile ("lwr %0, 2(%2)" : "=r"(tpage_hi) : "0"(tpage_hi), "r"(vb));
                                                                    *(unsigned int *)(spkt + 12) = clut_hi;
                                                                    __asm__ volatile ("lwr %0, 2(%1)" : "=r"(sub_uv_tail) : "r"(vc));
                                                                    *(unsigned int *)(spkt + 20) = tpage_hi;
                                                                    *(unsigned int *)(spkt + 28) = sub_uv_tail;
                                                                    __asm__ volatile ("mfc2 %0, $24" : "=r"(sopz));
                                                                    GTE_SWC2(12, *(int *)(spkt + 8));
                                                                    GTE_SWC2(13, *(int *)(spkt + 16));
                                                                    if (sopz != 0) {
                                                                        unsigned int nxt;
                                                                        GTE_SWC2(14, *(int *)(spkt + 24));
                                                                        nxt = (unsigned int)nxt_pkt << 8;
                                                                        spkt[3] = ft3_words;
                                                                        __asm__ volatile ("swl %0, 2(%1)" : : "r"(nxt), "r"(spkt) : "memory");
                                                                        ctx->subdiv_last = spkt;
                                                                        spkt = nxt_pkt;
                                                                    }
                                                                }
                                                                vpool++;
                                                                pstack++;
                                                            } while (i >= 0);
                                                            ctx->clip_pkt_out = spkt;
                                                            pstack -= 4;
                                                            vpool -= 4;
                                                        }
                                                        {
                                                            register int child __asm__("$7");
                                                            register int prev __asm__("$3");
                                                            child = 3;
                                                            goto L_next_child4;
                                                        L_child_loop4:
                                                            {
                                                                register SubdivVert *q0 __asm__("$9");
                                                                register SubdivVert *q1 __asm__("$10");
                                                                register SubdivVert *q2 __asm__("$14");
                                                                register SubdivVert *q3 __asm__("$13");
                                                                register int f0 __asm__("$6");
                                                                register int f1 __asm__("$5");
                                                                register int f2 __asm__("$3");
                                                                register int f3 __asm__("$4");
                                                                prev &= 3;
                                                                if ((child & 1) == 0) {
                                                                    register unsigned int off __asm__("$2");
                                                                    off = child << 2;
                                                                    q0 = *(SubdivVert **)(off + (unsigned int)pstack);
                                                                    off = (child << 4) + 16;
                                                                    q1 = (SubdivVert *)((unsigned char *)vpool + off);
                                                                    q2 = &vpool[0];
                                                                    off = (prev << 4) + 16;
                                                                    q3 = (SubdivVert *)((unsigned char *)vpool + off);
                                                                } else {
                                                                    register unsigned int off __asm__("$2");
                                                                    off = (prev << 4) + 16;
                                                                    q0 = (SubdivVert *)((unsigned char *)vpool + off);
                                                                    off = child << 2;
                                                                    q1 = *(SubdivVert **)(off + (unsigned int)pstack);
                                                                    off = (child << 4) + 16;
                                                                    q2 = (SubdivVert *)((unsigned char *)vpool + off);
                                                                    q3 = &vpool[0];
                                                                }
                                                                f0 = (unsigned short)q0->flags;
                                                                __asm__ volatile ("" : "=r"(f0) : "0"(f0));
                                                                f1 = (unsigned short)q1->flags;
                                                                f2 = (unsigned short)q2->flags;
                                                                f3 = (unsigned short)q3->flags;
                                                                child--;
                                                                if (((f0 & f1 & f2 & f3) & 0x1f) == 0) {
                                                                    register int md __asm__("$8");
                                                                    register int any_ovf __asm__("$2");
                                                                    register int can_sub __asm__("$8");
                                                                    md = ctx->subdiv_max_depth;
                                                                    any_ovf = f0 | f1;
                                                                    can_sub = depth < md;
                                                                    any_ovf = (any_ovf | f2 | f3) & 0x20;
                                                                    __asm__ ("" : "=r"(can_sub) : "0"(can_sub));
                                                                    if (any_ovf != 0) {
                                                                        pstack[4] = q0;
                                                                        if (can_sub) {
                                                                        L_push4:
                                                                            vpool += 5;
                                                                            pstack += 4;
                                                                            ctx->subdiv_idx[depth++] = child;
                                                                            pstack[1] = q1;
                                                                            pstack[2] = q2;
                                                                            pstack[3] = q3;
                                                                            goto L_subdiv4;
                                                                        }
                                                                    } else {
                                                                        register unsigned char *spkt __asm__("$5");
                                                                        register unsigned int sub_uv_clut __asm__("$2");
                                                                        register unsigned int sub_uv_tpage __asm__("$3");
                                                                        register int sopz1 __asm__("$4");
                                                                        register unsigned char *nxt_pkt __asm__("$6");
                                                                        __asm__ volatile (
                                                                            "lwc2 $12, 12(%0)\n\t"
                                                                            "lwc2 $13, 12(%1)\n\t"
                                                                            "lwc2 $14, 12(%2)"
                                                                            : : "r"(q1), "r"(q0), "r"(q2));
                                                                        spkt = (unsigned char *)ctx->clip_pkt_out;
                                                                        __asm__ volatile ("lwl %0, 165(%1)" : "=r"(sub_uv_clut) : "r"(ctx));
                                                                        __asm__ volatile ("nop; nop; c2 0x1400006");
                                                                        sub_uv_tpage = ctx->clip_tex;
                                                                        __asm__ volatile ("lwr %0, 2(%2)" : "=r"(sub_uv_clut) : "0"(sub_uv_clut), "r"(q1));
                                                                        __asm__ volatile ("lwr %0, 2(%2)" : "=r"(sub_uv_tpage) : "0"(sub_uv_tpage), "r"(q0));
                                                                        *(unsigned int *)(spkt + 12) = sub_uv_clut;
                                                                        __asm__ volatile ("lwr %0, 2(%1)" : "=r"(sub_uv_clut) : "r"(q2));
                                                                        *(unsigned int *)(spkt + 20) = sub_uv_tpage;
                                                                        __asm__ volatile ("lwr %0, 2(%1)" : "=r"(sub_uv_tpage) : "r"(q3));
                                                                        *(unsigned int *)(spkt + 28) = sub_uv_clut;
                                                                        __asm__ volatile ("mfc2 %0, $24" : "=r"(sopz1));
                                                                        __asm__ volatile ("lwc2 $12, 12(%0)" : : "r"(q3));
                                                                        *(unsigned int *)(spkt + 36) = sub_uv_tpage;
                                                                        {
                                                                            register unsigned int rgb __asm__("$3");
                                                                            register unsigned int xy1 __asm__("$2");
                                                                            rgb = ctx->clip_rgb;
                                                                            xy1 = *(unsigned int *)&q1->sx;
                                                                            __asm__ volatile ("" : "=r"(rgb), "=r"(xy1) : "0"(rgb), "1"(xy1));
                                                                            __asm__ volatile ("nop; nop; c2 0x1400006");
                                                                            *(unsigned int *)(spkt + 8) = xy1;
                                                                            *(unsigned int *)(spkt + 4) = rgb;
                                                                            __asm__ volatile ("" : : : "memory");
                                                                        }
                                                                        {
                                                                            register int ft4_words __asm__("$2");
                                                                            ft4_words = 9;
                                                                            nxt_pkt = spkt + 40;
                                                                            __asm__ volatile ("" : "=r"(ft4_words), "=r"(nxt_pkt) : "0"(ft4_words), "1"(nxt_pkt));
                                                                            spkt[3] = ft4_words;
                                                                        }
                                                                        {
                                                                            register unsigned int nxt __asm__("$2");
                                                                            nxt = (unsigned int)nxt_pkt << 8;
                                                                            __asm__ volatile ("swl %0, 2(%1)" : : "r"(nxt), "r"(spkt) : "memory");
                                                                        }
                                                                        {
                                                                            register int thresh __asm__("$3");
                                                                            register int sopz2 __asm__("$2");
                                                                            int cmp;
                                                                            thresh = ctx->u184.subdiv_thresh;
                                                                            __asm__ volatile ("mfc2 %0, $24" : "=r"(sopz2));
                                                                            GTE_SWC2(12, *(int *)(spkt + 32));
                                                                            sopz1 -= sopz2;
                                                                            GTE_SWC2(13, *(int *)(spkt + 16));
                                                                            if (sopz1 < 0) sopz1 = -sopz1;
                                                                            GTE_SWC2_V(14, *(int *)(spkt + 24));
                                                                            cmp = thresh < sopz1;
                                                                            __asm__ ("" : "=r"(cmp) : "0"(cmp));
                                                                            pstack[4] = q0;
                                                                            if ((cmp & can_sub) != 0) {
                                                                                goto L_push4;
                                                                            }
                                                                        }
                                                                        ctx->subdiv_last = spkt;
                                                                        ctx->clip_pkt_out = nxt_pkt;
                                                                    }
                                                                }
                                                            }
                                                        L_next_child4:
                                                            prev = child - 1;
                                                            if (child >= 0) goto L_child_loop4;
                                                            depth--;
                                                            child = ctx->subdiv_idx[depth];
                                                            pstack -= 4;
                                                            vpool -= 5;
                                                            if (depth >= 0) goto L_next_child4;
                                                        }
                                                        {
                                                            register unsigned int *sot __asm__("$4");
                                                            register unsigned char *head __asm__("$3");
                                                            register unsigned char *end __asm__("$2");
                                                            register unsigned char *last __asm__("$5");
                                                            sot = (unsigned int *)ctx->clip_ot;
                                                            head = (unsigned char *)ctx->clip_pkt;
                                                            end = (unsigned char *)ctx->clip_pkt_out;
                                                            last = (unsigned char *)ctx->subdiv_last;
                                                            if (head != end) {
                                                                register unsigned int hsh __asm__("$2");
                                                                register unsigned int ot_val __asm__("$3");
                                                                hsh = (unsigned int)head << 8;
                                                                __asm__ volatile ("lwl %0, 2(%1)" : "=r"(ot_val) : "r"(sot));
                                                                __asm__ volatile ("swl %0, 2(%1)" : : "r"(hsh), "r"(sot) : "memory");
                                                                __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_val), "r"(last) : "memory");
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                        pkt = (unsigned int *)ctx->clip_pkt_out;
                                        poly = ctx->poly_ptr;
                                        count = ctx->save_count;
                                        hdr = ctx->save_hdr;
                                        v0 = ctx->save_v0;
                                        v1 = ctx->save_v1;
                                        v2 = ctx->save_v2;
                                    } else {
                                        pkt[0] = 0x09000000;
                                        ADD_PRIM(ot_e, pkt);
                                        pkt[3] = uv0;
                                        pkt[5] = uv1;
                                        pkt[9] = uv2;
                                        __asm__ volatile ("swl %0, 29(%1)" : : "r"(uv2), "r"(pkt) : "memory");
                                        GTE_SWC2_V(12, pkt[8]);
                                        GTE_SWC2_V(13, pkt[2]);
                                        GTE_SWC2_V(14, pkt[6]);
                                        GTE_SWC2_V(22, pkt[1]);
                                        pkt += 10;
                                    }
                                }
                            }
                        }
                    }
                L_ft4_skip:
                    poly += 24;
                } while (count != 0);
            }
            mesh = ctx->mesh;
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    /* 7. POLY_GT3 */
    {
        register int count __asm__("$24");
        register unsigned char *poly __asm__("$10");
        count = mesh->n_gt3;
        poly = ctx->poly_ptr;
        if (count != 0) {
            register unsigned int *pkt __asm__("$8");
            register unsigned int hdr __asm__("$13");
            register unsigned char *verts __asm__("$3");
            register unsigned char *v0 __asm__("$19");
            register unsigned char *v1 __asm__("$18");
            register unsigned char *v2 __asm__("$17");
            pkt = ctx->pkt;
            hdr = *(unsigned int *)poly;
            verts = ctx->verts;
            { register unsigned int _i __asm__("$2"); _i = (hdr & 0x3ff) << 3; v0 = verts + _i; }
            { register unsigned int _i __asm__("$2"); _i = (hdr >> 7) & 0x1ff8; v1 = verts + _i; }
            { register unsigned int _i __asm__("$2"); _i = (hdr >> 17) & 0x1ff8; v2 = verts + _i; }
            __asm__ ("" : "=r"(count) : "0"(count));
            if (count != 0) {
                do {
                    register int flg __asm__("$15");
                    register int minz __asm__("$9");
                    register int maxz __asm__("$12");
                    register int sz2 __asm__("$4");
                    register int sz3 __asm__("$5");
                    register int cull __asm__("$4");
                    
                    register int ot_bias __asm__("$14");
                    register int near_z __asm__("$11");
                    register int hdr_sh __asm__("$20");
                    register unsigned int cur_hdr __asm__("$6");
                    register unsigned int w1 __asm__("$7");
                    register unsigned int nofog __asm__("$21");
                    register unsigned int *ot_e __asm__("$11");
                    GTE_LOAD_V012(v2, v1, v0);
                    count--;
                    cur_hdr = hdr;
                    GTE_RTPT();
                    hdr = *(unsigned int *)(poly + 32);
                    w1 = *(unsigned int *)(poly + 4);
                    {
                        register unsigned int _i __asm__("$2");
                        _i = (hdr & 0x3ff) << 3;
                        __asm__ volatile ("" : "=r"(_i) : "0"(_i));
                        hdr_sh = (int)(cur_hdr << 1);
                        verts = ctx->verts;
                        near_z = ctx->near_z;
                        v0 = verts + _i;
                        _i = (hdr >> 7) & 0x1ff8;
                        v1 = verts + _i;
                        _i = (hdr >> 17) & 0x1ff8;
                        v2 = verts + _i;
                    }
                    __asm__ volatile ("cfc2 %0, $31" : "=r"(flg));
                    GTE_MFC2(17, minz);
                    GTE_MFC2(18, sz2);
                    GTE_MFC2(19, sz3);
                    { register int _s __asm__("$2"); _s = hdr_sh >> 31; ot_bias = _s & 0x60; }
                    GTE_NCLIP();
                    COURSE_TRI_MINMAX_Z(minz, maxz, sz2, sz3);
                    nofog = w1 & 0x400;
                    GTE_MFC2(24, cull);
                    {
                        register int _lt __asm__("$2");
                        _lt = maxz < near_z;
                        GTE_SWC2(12, *(int *)&COURSE_CLIP_V(ctx)[2].sx);
                        if (!_lt) {
                            cull &= (int)cur_hdr;
                            if (flg < 0) {
                                cull = 0;
                                if ((int)cur_hdr < 0) {
                                    __asm__ volatile (
                                        "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                        "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                        "swc2 $4, %4\n\tswc2 $5, %5"
                                        : "=m"(*(int *)&COURSE_CLIP_V(ctx)[2].pos.vx), "=m"(*(int *)&COURSE_CLIP_V(ctx)[2].pos.vz),
                                          "=m"(*(int *)&COURSE_CLIP_V(ctx)[1].pos.vx), "=m"(*(int *)&COURSE_CLIP_V(ctx)[1].pos.vz),
                                          "=m"(*(int *)&COURSE_CLIP_V(ctx)[0].pos.vx), "=m"(*(int *)&COURSE_CLIP_V(ctx)[0].pos.vz));
                                    COURSE_CLIP_BACKFACE_TEST(ctx, &COURSE_CLIP_V(ctx)[1].pos, &COURSE_CLIP_V(ctx)[0].pos, &COURSE_CLIP_V(ctx)[2].pos, cull);
                                }
                            }
                            GTE_SWC2(13, *(int *)&COURSE_CLIP_V(ctx)[1].sx);
                            if (cull >= 0) {
                                register int z __asm__("$4");
                                register int fog __asm__("$3");
                                register int sh __asm__("$2");
                                sh = ctx->pos_shift;
                                z = maxz << sh;
                                if (hdr_sh >= 0) z = minz << sh;
                                z >>= 13;
                                {
                                    register int _lt4k __asm__("$2");
                                    _lt4k = z < 4096;
                                    GTE_SWC2(14, *(int *)&COURSE_CLIP_V(ctx)[0].sx);
                                    if (!_lt4k) z = 4095;
                                }
                                fog = 0;
                                if (nofog == 0) {
                                    register unsigned short *flut __asm__("$3");
                                    register unsigned int _fi __asm__("$2");
                                    flut = ctx->fog_lut;
                                    _fi = z << 1;
                                    fog = *(unsigned short *)(_fi + (unsigned int)flut);
                                }
                                {
                                    register unsigned int c0 __asm__("$2");
                                    register unsigned int *ot __asm__("$3");
                                    register unsigned int _o __asm__("$2");
                                    c0 = *(unsigned int *)(poly + 8);
                                    __asm__ volatile (
                                        ".set noreorder\n\t"
                                        "lwc2 $21, 24(%0)\n\t"
                                        "lwc2 $22, 28(%0)\n\t"
                                        "mtc2 %1, $6\n\t"
                                        "mtc2 %1, $20\n\t"
                                        "mtc2 %2, $8\n\t"
                                        ".set reorder"
                                        : : "r"(poly), "r"(c0), "r"(fog));
                                    ot = ctx->ot;
                                    __asm__ volatile ("" : "=r"(ot) : "0"(ot));
                                    ot_bias += z;
                                    __asm__ volatile ("" : "=r"(ot_bias) : "0"(ot_bias));
                                    __asm__ volatile ("nop; nop; c2 0xf8002a");
                                    _o = ot_bias << 2;
                                    ot_e = (unsigned int *)((unsigned char *)ot + _o);
                                }
                                COURSE_BBOX3_CHECK_GT3(COURSE_CLIP_V(ctx)[0].sx, COURSE_CLIP_V(ctx)[1].sx, COURSE_CLIP_V(ctx)[2].sx,
                                            COURSE_CLIP_V(ctx)[0].sy, COURSE_CLIP_V(ctx)[1].sy, COURSE_CLIP_V(ctx)[2].sy,
                                            flg, goto L_gt3_skip);
                                {
                                    register unsigned int uv0 __asm__("$4");
                                    register unsigned int uv1 __asm__("$5");
                                    register unsigned int uv2 __asm__("$6");
                                    uv0 = *(unsigned int *)(poly + 12);
                                    uv1 = *(unsigned int *)(poly + 16);
                                    uv2 = *(unsigned int *)(poly + 20);
                                    if (flg < 0) {
                                        ctx->poly_ptr = poly;
                                        ctx->save_count = count;
                                        ctx->save_hdr = hdr;
                                        ctx->save_v0 = v0;
                                        ctx->save_v1 = v1;
                                        ctx->save_v2 = v2;
                                        ctx->clip_ot = ot_e;
                                        ctx->clip_pkt = pkt;
                                        ctx->u184.clip_nverts = 3;
                                        ctx->clip_tex = uv1;
                                        __asm__ volatile ("swl %0, 165(%1)" : : "r"(uv0), "r"(ctx) : "memory");
                                        { register unsigned int _t __asm__("$2"); _t = ((uv0 << 7) & 0x7f80) | 0x40; __asm__ volatile ("" : "=r"(_t) : "0"(_t)); COURSE_CLIP_V(ctx)[0].u = _t; }
                                        { register unsigned int _t __asm__("$2"); _t = ((uv0 >> 1) & 0x7f80) | 0x40; __asm__ volatile ("" : "=r"(_t) : "0"(_t)); COURSE_CLIP_V(ctx)[0].v = _t; }
                                        { register unsigned int _t __asm__("$2"); _t = ((uv1 << 7) & 0x7f80) | 0x40; __asm__ volatile ("" : "=r"(_t) : "0"(_t)); COURSE_CLIP_V(ctx)[1].u = _t; }
                                        { register unsigned int _t __asm__("$2"); _t = ((uv1 >> 1) & 0x7f80) | 0x40; __asm__ volatile ("" : "=r"(_t) : "0"(_t)); COURSE_CLIP_V(ctx)[1].v = _t; }
                                        { register unsigned int _t __asm__("$2"); _t = ((uv2 << 7) & 0x7f80) | 0x40; __asm__ volatile ("" : "=r"(_t) : "0"(_t)); COURSE_CLIP_V(ctx)[2].u = _t; }
                                        { register unsigned int _t __asm__("$2"); _t = ((uv2 >> 1) & 0x7f80) | 0x40; __asm__ volatile ("" : "=r"(_t) : "0"(_t)); COURSE_CLIP_V(ctx)[2].v = _t; }
                                        GTE_SWC2_V(20, ctx->clip_rgb);
                                        GTE_SWC2_V(20, COURSE_CLIP_V(ctx)[0].rgb);
                                        GTE_SWC2_V(21, COURSE_CLIP_V(ctx)[1].rgb);
                                        GTE_SWC2_V(22, COURSE_CLIP_V(ctx)[2].rgb);
                                        __asm__ volatile (
                                            "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                            "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                            "swc2 $4, %4\n\tswc2 $5, %5"
                                            : "=m"(*(int *)&COURSE_CLIP_V(ctx)[2].pos.vx), "=m"(*(int *)&COURSE_CLIP_V(ctx)[2].pos.vz),
                                              "=m"(*(int *)&COURSE_CLIP_V(ctx)[1].pos.vx), "=m"(*(int *)&COURSE_CLIP_V(ctx)[1].pos.vz),
                                              "=m"(*(int *)&COURSE_CLIP_V(ctx)[0].pos.vx), "=m"(*(int *)&COURSE_CLIP_V(ctx)[0].pos.vz));
                                        clip_poly_gt(ctx);
                                        pkt = (unsigned int *)ctx->clip_pkt_out;
                                        poly = ctx->poly_ptr;
                                        count = ctx->save_count;
                                        hdr = ctx->save_hdr;
                                        v0 = ctx->save_v0;
                                        v1 = ctx->save_v1;
                                        v2 = ctx->save_v2;
                                    } else {
                                        pkt[0] = 0x09000000;
                                        ADD_PRIM(ot_e, pkt);
                                        pkt[3] = uv0;
                                        pkt[6] = uv1;
                                        pkt[9] = uv2;
                                        GTE_SWC2_V(12, pkt[8]);
                                        GTE_SWC2_V(13, pkt[5]);
                                        GTE_SWC2_V(14, pkt[2]);
                                        GTE_SWC2_V(20, pkt[1]);
                                        GTE_SWC2_V(21, pkt[4]);
                                        GTE_SWC2_V(22, pkt[7]);
                                        pkt += 10;
                                    }
                                }
                            }
                        }
                    }
                L_gt3_skip:
                    poly += 32;
                } while (count != 0);
            }
            mesh = ctx->mesh;
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    /* 8. POLY_GT4 */
    {
        register int count __asm__("$18");
        register unsigned char *poly __asm__("$12");
        count = mesh->n_gt4;
        poly = ctx->poly_ptr;
        if (count != 0) {
            register unsigned int *pkt __asm__("$8");
            register unsigned int hdr __asm__("$13");
            register unsigned char *verts __asm__("$7");
            register unsigned char *v0 __asm__("$21");
            register unsigned char *v1 __asm__("$20");
            register unsigned char *v2 __asm__("$19");
            pkt = ctx->pkt;
            hdr = *(unsigned int *)poly;
            verts = ctx->verts;
            { register unsigned int _i __asm__("$2"); _i = (hdr & 0x3ff) << 3; v0 = verts + _i; }
            { register unsigned int _i __asm__("$2"); _i = (hdr >> 7) & 0x1ff8; v1 = verts + _i; }
            { register unsigned int _i __asm__("$2"); _i = (hdr >> 17) & 0x1ff8; v2 = verts + _i; }
            __asm__ ("" : "=r"(count) : "0"(count));
            if (count != 0) {
                do {
                    register int rtpt_flag __asm__("$17");
                    register int flg __asm__("$14");
                    register int minz __asm__("$9");
                    register int maxz __asm__("$10");
                    register int near_z __asm__("$14");
                    register int shift __asm__("$15");
                    register int hdr_sh __asm__("$24");
                    register unsigned int cur_hdr __asm__("$11");
                    register unsigned short *fog_lut __asm__("$22");
                    register unsigned int *ot_e __asm__("$9");
                                        register unsigned int nofog __asm__("$25");
register unsigned int w1 __asm__("$3");
                    register unsigned int v3_w0 __asm__("$4");
                    register unsigned int v3_w1 __asm__("$5");
                    register int opz1 __asm__("$4");
                    register int opz2 __asm__("$2");
                    register int sz2 __asm__("$5");
                    register int sz3 __asm__("$6");
                    register int cull __asm__("$4");
                    int rtps_flag, sz4;
                    GTE_LWC2_V3_SAVE0(v1, v2, v0, *(int *)&COURSE_CLIP_V(ctx)[1].pos.vx, *(int *)&COURSE_CLIP_V(ctx)[1].pos.vz);
                    verts = ctx->verts;
                    __asm__ volatile ("" : "=r"(verts) : "0"(verts));
                    cur_hdr = hdr;
                    GTE_RTPT();
                    w1 = *(unsigned int *)(poly + 4);
                    hdr = *(unsigned int *)(poly + 36);
                    {
                        register unsigned int *v3 __asm__("$2");
                        v3 = (unsigned int *)(verts + ((w1 & 0x3ff) << 3));
                        v3_w0 = v3[0];
                        v3_w1 = v3[1];
                    }
                    GTE_SWC2_V(12, *(int *)&COURSE_CLIP_V(ctx)[1].sx);
                    GTE_SWC2_V(12, pkt[5]);
                    __asm__ volatile ("cfc2 %0, $31" : "=r"(rtpt_flag));
                    near_z = ctx->near_z;
                    __asm__ volatile ("" : "=r"(near_z) : "0"(near_z));
                    count--;
                    GTE_NCLIP();
                    {
                        register unsigned int _i __asm__("$2");
                        _i = (hdr & 0x3ff) << 3; v0 = verts + _i;
                        _i = (hdr >> 7) & 0x1ff8; v1 = verts + _i;
                    }
                    __asm__ volatile (
                        ".set noreorder\n\t"
                        "mtc2 %1, $0\n\t"
                        "mtc2 %2, $1\n\t"
                        "mfc2 %0, $24\n\t"
                        ".set reorder"
                        : "=r"(opz1) : "r"(v3_w0), "r"(v3_w1));
                    GTE_MFC2(17, minz);
                    GTE_MFC2(18, sz2);
                    GTE_MFC2(19, sz3);
                    hdr_sh = (int)(cur_hdr << 1);
                    nofog = w1 & 0x400;
                    GTE_RTPS();
                    {
                        register unsigned int _i __asm__("$2");
                        _i = (hdr >> 17) & 0x1ff8; v2 = verts + _i;
                    }
                    COURSE_QUAD_MINMAX_Z(minz, maxz, sz2, sz3, opz1);
                    __asm__ volatile ("cfc2 %0, $31" : "=r"(rtps_flag));
                    GTE_MFC2(19, sz4);
                    shift = ctx->pos_shift;
                    fog_lut = ctx->fog_lut;
                    GTE_NCLIP();
                    {
                        register int _c __asm__("$2");
                        _c = maxz < sz4;
                        if (_c) maxz = sz4;
                        _c = sz4 < minz;
                        if (_c) minz = sz4;
                    }
                    {
                        register int _lt __asm__("$2");
                        _lt = maxz < near_z;
                        flg = rtpt_flag | rtps_flag;
                        if (!_lt) {
                            GTE_MFC2(24, opz2);
                            
                            GTE_SWC2_V(12, *(int *)&COURSE_CLIP_V(ctx)[2].sx);
                            opz1 &= opz2; cull = opz1 & (int)cur_hdr;
                            if (flg < 0) {
                                cull = 0;
                                if ((int)cur_hdr < 0) {
                                    __asm__ volatile (
                                        "swc2 $2, %0\n\tswc2 $3, %1\n\t"
                                        "swc2 $4, %2\n\tswc2 $5, %3"
                                        : "=m"(*(int *)&COURSE_CLIP_V(ctx)[2].pos.vx), "=m"(*(int *)&COURSE_CLIP_V(ctx)[2].pos.vz),
                                          "=m"(*(int *)&COURSE_CLIP_V(ctx)[0].pos.vx), "=m"(*(int *)&COURSE_CLIP_V(ctx)[0].pos.vz));
                                    COURSE_CLIP_BACKFACE_TEST(ctx, &COURSE_CLIP_V(ctx)[1].pos, &COURSE_CLIP_V(ctx)[0].pos, &COURSE_CLIP_V(ctx)[2].pos, cull);
                                }
                            }
                            GTE_SWC2(13, *(int *)&COURSE_CLIP_V(ctx)[0].sx);
                            if (cull >= 0) {
                                register int z __asm__("$3");
                                register int fog __asm__("$2");
                                z = maxz << shift;
                                if (hdr_sh >= 0) z = minz << shift;
                                z >>= 13;
                                {
                                    register int _lt4k __asm__("$2");
                                    _lt4k = z < 4096;
                                    GTE_SWC2(14, *(int *)&COURSE_CLIP_V(ctx)[3].sx);
                                    if (!_lt4k) z = 4095;
                                }
                                {
                                    fog = 0;
                                    if (nofog == 0) {
                                        fog = fog_lut[z];
                                    }
                                }
                                __asm__ volatile (
                                    ".set noreorder\n\t"
                                    "lwc2 $6, 8(%0)\n\t"
                                    "mtc2 %1, $8\n\t"
                                    ".set reorder"
                                    : : "r"(poly), "r"(fog));
                                {
                                    register int ot_bias __asm__("$2");
                                    register unsigned int *ot __asm__("$3");
                                    register unsigned int c0 __asm__("$2");
                                    register unsigned int c1 __asm__("$3");
                                    register unsigned int c2 __asm__("$4");
                                    register unsigned int c3 __asm__("$5");
                                    ot_bias = (hdr_sh >> 31) & 0x60;
                                    __asm__ volatile ("nop; nop; c2 0x780010");
                                    ot_bias = (ot_bias + z) << 2;
                                    ot = ctx->ot;
                                    c2 = *(unsigned int *)(poly + 28);
                                    c3 = *(unsigned int *)(poly + 32);
                                    ot_e = (unsigned int *)((unsigned char *)ot + ot_bias);
                                    __asm__ volatile ("" : "=r"(ot_e) : "0"(ot_e));
                                    c1 = *(unsigned int *)(poly + 24);
                                    GTE_MFC2(22, c0);
                                    __asm__ volatile (
                                        ".set noreorder\n\t"
                                        "mtc2 %0, $20\n\t"
                                        "mtc2 %1, $21\n\t"
                                        "mtc2 %2, $22\n\t"
                                        ".set reorder"
                                        : : "r"(c1), "r"(c2), "r"(c3));
                                    ctx->clip_rgb = c0;
                                    COURSE_CLIP_V(ctx)[0].rgb = c0;
                                    __asm__ volatile ("nop; nop; c2 0xf8002a");
                                    pkt[1] = c0;
                                }
                                COURSE_BBOX4_CHECK_G(COURSE_CLIP_V(ctx)[0].sx, COURSE_CLIP_V(ctx)[1].sx, COURSE_CLIP_V(ctx)[2].sx, COURSE_CLIP_V(ctx)[3].sx,
                                            COURSE_CLIP_V(ctx)[0].sy, COURSE_CLIP_V(ctx)[1].sy, COURSE_CLIP_V(ctx)[2].sy, COURSE_CLIP_V(ctx)[3].sy,
                                            flg, goto L_gt4_skip);
                                {
                                    register unsigned int uv2 __asm__("$5");
                                    register unsigned int uv0 __asm__("$6");
                                    register unsigned int uv1 __asm__("$7");
                                    uv2 = *(unsigned int *)(poly + 20);
                                    uv0 = *(unsigned int *)(poly + 12);
                                    uv1 = *(unsigned int *)(poly + 16);
                                    if (flg < 0) {
                                        unsigned int u2, v2_uv;
                                        ctx->poly_ptr = poly;
                                        ctx->save_count = count;
                                        ctx->save_hdr = hdr;
                                        ctx->save_v0 = v0;
                                        ctx->save_v1 = v1;
                                        ctx->save_v2 = v2;
                                        ctx->clip_ot = ot_e;
                                        ctx->clip_pkt = pkt;
                                        ctx->u184.clip_nverts = 4;
                                        ctx->clip_tex = uv1;
                                        __asm__ volatile ("swl %0, 165(%1)" : : "r"(uv0), "r"(ctx) : "memory");
                                        u2 = (uv2 << 7);
                                        v2_uv = (uv2 >> 1);
                                        uv2 >>= 16;
                                        __asm__ ("" : "=r"(u2), "=r"(v2_uv), "=r"(uv2) : "0"(u2), "1"(v2_uv), "2"(uv2));
                                        { register unsigned int _t __asm__("$2"); _t = ((uv0 << 7) & 0x7f80) | 0x40; __asm__ volatile ("" : "=r"(_t) : "0"(_t)); COURSE_CLIP_V(ctx)[0].u = _t; }
                                        { register unsigned int _t __asm__("$2"); _t = ((uv0 >> 1) & 0x7f80) | 0x40; __asm__ volatile ("" : "=r"(_t) : "0"(_t)); COURSE_CLIP_V(ctx)[0].v = _t; }
                                        COURSE_CLIP_V(ctx)[1].u = ((uv1 << 7) & 0x7f80) | 0x40;
                                        {
                                            register unsigned int v1v __asm__("$2");
                                            __asm__ volatile ("" : "=r"(u2), "=r"(v2_uv) : "0"(u2), "1"(v2_uv));
                                            v1v = ((uv1 >> 1) & 0x7f80) | 0x40;
                                            u2 = (u2 & 0x7f80) | 0x40;
                                            v2_uv = (v2_uv & 0x7f80) | 0x40;
                                            COURSE_CLIP_V(ctx)[1].v = v1v;
                                        }
                                        { register unsigned int _t __asm__("$2"); _t = ((uv2 << 7) & 0x7f80) | 0x40; __asm__ volatile ("" : "=r"(_t) : "0"(_t)); COURSE_CLIP_V(ctx)[3].u = _t; }
                                        COURSE_CLIP_V(ctx)[2].u = u2;
                                        COURSE_CLIP_V(ctx)[2].v = v2_uv;
                                        { register unsigned int _t __asm__("$2"); _t = ((uv2 >> 1) & 0x7f80) | 0x40; __asm__ volatile ("" : "=r"(_t) : "0"(_t)); COURSE_CLIP_V(ctx)[3].v = _t; }
                                        GTE_SWC2_V(20, COURSE_CLIP_V(ctx)[1].rgb);
                                        GTE_SWC2_V(21, COURSE_CLIP_V(ctx)[2].rgb);
                                        GTE_SWC2_V(22, COURSE_CLIP_V(ctx)[3].rgb);
                                        __asm__ volatile (
                                            "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                            "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                            "swc2 $4, %4\n\tswc2 $5, %5"
                                            : "=m"(*(int *)&COURSE_CLIP_V(ctx)[3].pos.vx), "=m"(*(int *)&COURSE_CLIP_V(ctx)[3].pos.vz),
                                              "=m"(*(int *)&COURSE_CLIP_V(ctx)[2].pos.vx), "=m"(*(int *)&COURSE_CLIP_V(ctx)[2].pos.vz),
                                              "=m"(*(int *)&COURSE_CLIP_V(ctx)[0].pos.vx), "=m"(*(int *)&COURSE_CLIP_V(ctx)[0].pos.vz));
                                        clip_poly_gt(ctx);
                                        pkt = (unsigned int *)ctx->clip_pkt_out;
                                        poly = ctx->poly_ptr;
                                        count = ctx->save_count;
                                        hdr = ctx->save_hdr;
                                        v0 = ctx->save_v0;
                                        v1 = ctx->save_v1;
                                        v2 = ctx->save_v2;
                                    } else {
                                        pkt[0] = 0x0c000000;
                                        ADD_PRIM(ot_e, pkt);
                                        pkt[3] = uv0;
                                        pkt[6] = uv1;
                                        pkt[12] = uv2;
                                        __asm__ volatile ("swl %0, 37(%1)" : : "r"(uv2), "r"(pkt) : "memory");
                                        GTE_SWC2_V(12, pkt[11]);
                                        GTE_SWC2_V(13, pkt[2]);
                                        GTE_SWC2_V(14, pkt[8]);
                                        GTE_SWC2_V(20, pkt[4]);
                                        GTE_SWC2_V(21, pkt[10]);
                                        GTE_SWC2_V(22, pkt[7]);
                                        pkt += 13;
                                    }
                                }
                            }
                        }
                    }
                L_gt4_skip:
                    poly += 36;
                } while (count != 0);
            }
            mesh = ctx->mesh;
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    __asm__ ("" : : "r"(mesh));
    return mesh;
}
