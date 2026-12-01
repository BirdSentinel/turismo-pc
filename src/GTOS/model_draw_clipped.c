#include <sys/types.h>
#include <libgte.h>
#include "gt_render.h"

int clip_poly_flat(void *);
int clip_poly_ft(void *);
int clip_poly_g(void *);
int clip_poly_gt(void *);

typedef struct {
    unsigned int header_padding[2];
    void *poly_stream;      /* 8 */
    unsigned int padC[8];
    unsigned short num_f3;  /* 44 */
    unsigned short num_f4;  /* 46 */
    unsigned short num_g3;  /* 48 */
    unsigned short num_g4;  /* 50 */
    unsigned short num_ft3; /* 52 */
    unsigned short num_ft4; /* 54 */
    unsigned short num_gt3; /* 56 */
    unsigned short num_gt4; /* 58 */
} ModelHeader;

typedef struct {
    unsigned short clip_flags; /* 0 */
    unsigned char u;           /* 2 */
    unsigned char v;           /* 3 */
    SVECTOR pos;               /* 4 */
    union {
        unsigned int sxy;
        struct { short sx, sy; } s;
    } sc;                      /* 12 */
} SubVert; /* 16 bytes */

typedef struct {
    SVECTOR pos;               /* 0 */
    union {
        unsigned int sxy;
        struct { short sx, sy; } s;
    } sc;                      /* 8 */
    short u;                   /* 12 */
    short v;                   /* 14 */
    unsigned int rgb;          /* 16 */
    int pad[3];                /* 20..31 */
} ClipVert; /* 32 bytes */

typedef struct {
    short camera_ptr_lo;
    short camera_ptr_hi;
    short scr_w;               /* 4 */
    short scr_h;               /* 6 */
    unsigned short near_z;     /* 8 */
    short after_near_z_padding[15];
    unsigned short pos_shift;  /* 40 */
    short mat_shift;           /* 42 */
    int cam_pos[3];            /* 44..55 */
    SVECTOR obj_cam;           /* 56..63 */
    short cam_mat[10];         /* 64..83 */
    int cam_trans[3];          /* 84..95 */
    short mv_mat[10];          /* 96..115 */
    int after_mv_mat_padding[10]; /* 116..155 */
    unsigned int clip_rgb;     /* 156 (sub_rgb0) */
    unsigned int sub_rgb1;     /* 160 */
    union {
        unsigned int clut_tp;
        struct { unsigned short clut, tpage; } s;
    } sub_ct;                  /* 164 */
    unsigned int *clip_ot;     /* 168 (sub_ot) */
    unsigned char *clip_pkt;   /* 172 (sub_head) */
    unsigned char *sub_tail;   /* 176 */
    unsigned char *clip_pkt_out; /* 180 (sub_cur) */
    union {
        int sub_thresh;
        short clip_nverts;
    } u184;
    unsigned short sub_max_d;  /* 188 */
    unsigned short after_sub_max_d_padding[3]; /* 190..195 */
    signed char sub_idx[8];    /* 196..203 */
    SubVert *sub_stack[25];    /* 204..303 */
    union {
        SubVert sub_verts[29]; /* 304..767 */
        struct {
            int pad[5];        /* 304..323 */
            ClipVert v[4];     /* 324..451 */
        } clip;
    } u304;                    /* 304..767 */
    int before_env_v_padding;  /* 768..771 */
    SVECTOR env_v[4];          /* 772..803 */
    int after_env_v_padding[25]; /* 804..903 */
    unsigned int uv_clut_base; /* 904 */
    short flip_cull;           /* 908 */
    short after_flip_cull_padding; /* 910 */
    unsigned int env_mask;     /* 912 */
    unsigned int env_clut_tp;  /* 916 */
    short gte_off_x;           /* 920 */
    short gte_off_y;           /* 922 */
    int after_gte_off_padding; /* 924 */
    unsigned int *ot;          /* 928 */
    unsigned char *pkt;        /* 932 */
    ModelHeader *model;        /* 936 */
    SVECTOR *verts;            /* 940 */
    SVECTOR *normals;          /* 944 */
    unsigned int gte_llm[5];   /* 948..967 */
    unsigned int env_rgb3;     /* 968 */
    unsigned int env_rgb4;     /* 972 */
    SVECTOR *save_v0;          /* 976 */
    SVECTOR *save_v1;          /* 980 */
    SVECTOR *save_v2;          /* 984 */
    int after_saved_verts_padding; /* 988 */
    unsigned char *poly_ptr;   /* 992 */
    int save_count;            /* 996 */
    unsigned int save_w0;      /* 1000 */
    unsigned int saved_quad_sxy;    /* 1004 */
} RenderCtx;

#define GTE_CFC2(reg, dst) __asm__ volatile ("cfc2 %0, $" #reg : "=r"(dst))
#define GTE_CTC2(reg, val) __asm__ volatile ("ctc2 %0, $" #reg : : "r"(val))

static inline int clip_backface_test(RenderCtx *ctx)
{
    register int cx __asm__("$5");
    register int cy __asm__("$6");
    register int cz __asm__("$7");
    register int m1 __asm__("$5");
    register int m2 __asm__("$6");
    register int m3 __asm__("$7");
    register int r0 __asm__("$3");
    register int r1 __asm__("$4");
    register int r2 __asm__("$2");
    register int n1 __asm__("$3");
    register int n2 __asm__("$2");
    register int n3 __asm__("$4");

    cx = ctx->obj_cam.vx;
    cy = ctx->obj_cam.vy;
    cz = ctx->obj_cam.vz;
    __asm__ volatile ("" : "=r"(cx), "=r"(cy), "=r"(cz) : "0"(cx), "1"(cy), "2"(cz));
    {
        register int a0 __asm__("$2");
        register int a1 __asm__("$3");
        register int b1 __asm__("$4");
        a0 = ctx->u304.clip.v[1].pos.vx;
        a1 = ctx->u304.clip.v[1].pos.vy;
        a0 -= cx;
        GTE_CTC2(0, a0);
        a1 -= cy;
        a0 = ctx->u304.clip.v[1].pos.vz;
        GTE_CTC2(2, a1);
        a1 = ctx->u304.clip.v[2].pos.vx;
        a0 -= cz;
        GTE_CTC2(4, a0);
        a1 -= cx;
        b1 = ctx->u304.clip.v[2].pos.vy;
        __asm__ volatile ("mtc2 %0, $9" : : "r"(a1));
        a0 = ctx->u304.clip.v[2].pos.vz;
        b1 -= cy;
        __asm__ volatile ("mtc2 %0, $10" : : "r"(b1));
        a0 -= cz;
        __asm__ volatile ("mtc2 %0, $11" : : "r"(a0));
    }
    {
        register int c0 __asm__("$3");
        register int c1 __asm__("$4");
        register int c2 __asm__("$2");
        c0 = ctx->u304.clip.v[0].pos.vx;
        c1 = ctx->u304.clip.v[0].pos.vy;
        __asm__ volatile ("nop; nop; c2 0x170000c");
        c2 = ctx->u304.clip.v[0].pos.vz;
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
    {
        register int p0 __asm__("$3");
        register int p1 __asm__("$2");
        p0 = m1 & 0xfff; p1 = m2 & 0xfff;
        GTE_CTC2(16, p0 | (p1 << 16));
        m1 >>= 12; m2 >>= 12;
        p0 = m3 & 0xfff; p1 = m1 & 0xfff;
        GTE_CTC2(17, p0 | (p1 << 16));
        m3 >>= 12; m1 >>= 12;
        p0 = m2 & 0xfff; p1 = m3 & 0xfff;
        GTE_CTC2(18, p0 | (p1 << 16));
        m2 >>= 12; m3 >>= 12;
        p1 = m1 & 0xffff; p0 = m2 << 16;
        GTE_CTC2(19, p1 | p0);
        GTE_CTC2(20, m3);
    }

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
    n3 += n2;
    __asm__ volatile ("" : "=r"(n3) : "0"(n3));
    return n3;
}

static inline void restore_gte_env(RenderCtx *ctx)
{
    int ox = ctx->gte_off_x;
    int oy = ctx->gte_off_y;
    unsigned int l0, l1;
    GTE_CTC2(13, ox);
    GTE_CTC2(14, oy);
    __asm__ volatile (
        ".set noreorder\n\t"
        "lw %1, %2\n\t"
        "lw %0, %3\n\t"
        "ctc2 %1, $8\n\t"
        "lw %1, %4\n\t"
        "ctc2 %0, $9\n\t"
        "lw %0, %5\n\t"
        "ctc2 %1, $10\n\t"
        "lw %1, %6\n\t"
        "ctc2 %0, $11\n\t"
        "ctc2 %1, $12\n\t"
        ".set reorder"
        : "=&r"(l0), "=&r"(l1)
        : "m"(ctx->gte_llm[0]), "m"(ctx->gte_llm[1]),
          "m"(ctx->gte_llm[2]), "m"(ctx->gte_llm[3]),
          "m"(ctx->gte_llm[4]));
}

#define SAVE_V012_CLIP(ctx) do { \
    GTE_SWC2_V(0, *(int *)&(ctx)->u304.clip.v[2].pos.vx); \
    GTE_SWC2_V(1, *(int *)&(ctx)->u304.clip.v[2].pos.vz); \
    GTE_SWC2_V(2, *(int *)&(ctx)->u304.clip.v[1].pos.vx); \
    GTE_SWC2_V(3, *(int *)&(ctx)->u304.clip.v[1].pos.vz); \
    GTE_SWC2_V(4, *(int *)&(ctx)->u304.clip.v[0].pos.vx); \
    GTE_SWC2_V(5, *(int *)&(ctx)->u304.clip.v[0].pos.vz); \
} while (0)

#define SAVE_V012_QUAD_CLIP(ctx) do { \
    GTE_SWC2_V(0, *(int *)&(ctx)->u304.clip.v[3].pos.vx); \
    GTE_SWC2_V(1, *(int *)&(ctx)->u304.clip.v[3].pos.vz); \
    GTE_SWC2_V(2, *(int *)&(ctx)->u304.clip.v[2].pos.vx); \
    GTE_SWC2_V(3, *(int *)&(ctx)->u304.clip.v[2].pos.vz); \
    GTE_SWC2_V(4, *(int *)&(ctx)->u304.clip.v[0].pos.vx); \
    GTE_SWC2_V(5, *(int *)&(ctx)->u304.clip.v[0].pos.vz); \
} while (0)

#define CHECK_SCREEN_TRI(ctx, flag, skip_lbl) do { \
    register int _min __asm__("$2"); \
    register int _a __asm__("$3"); \
    register int _b __asm__("$6"); \
    register int _max __asm__("$7"); \
    register int _c1 __asm__("$4"); \
    register int _c2 __asm__("$5"); \
    register int _cap __asm__("$9"); \
    int _lim, _span; \
    GTE_SWC2_V(12, (ctx)->u304.clip.v[2].sc.sxy); \
    GTE_SWC2_V(13, (ctx)->u304.clip.v[1].sc.sxy); \
    GTE_SWC2_V(14, (ctx)->u304.clip.v[0].sc.sxy); \
    _min = (ctx)->u304.clip.v[0].sc.s.sx; \
    _a = (ctx)->u304.clip.v[1].sc.s.sx; \
    _b = (ctx)->u304.clip.v[2].sc.s.sx; \
    _max = _min; \
    _c1 = _a < _min; _c2 = _min < _a; \
    if (_c1) _min = _a; \
    if (_c2) _max = _a; \
    _c1 = _b < _min; _c2 = _max < _b; \
    if (_c1) _min = _b; \
    if (_c2) _max = _b; \
    _cap = 1023; \
    _lim = (ctx)->scr_w; \
    _span = _max - _min; \
    if (_max <= 0 || _min >= _lim) goto skip_lbl; \
    { register int _rem __asm__("$2"); _rem = _cap - _span; (flag) |= _rem; } \
    _min = (ctx)->u304.clip.v[0].sc.s.sy; \
    _a = (ctx)->u304.clip.v[1].sc.s.sy; \
    _b = (ctx)->u304.clip.v[2].sc.s.sy; \
    _max = _min; \
    _c1 = _a < _min; _c2 = _min < _a; \
    if (_c1) _min = _a; \
    if (_c2) _max = _a; \
    _c1 = _b < _min; _c2 = _max < _b; \
    if (_c1) _min = _b; \
    if (_c2) _max = _b; \
    _cap = 511; \
    _lim = (ctx)->scr_h; \
    _span = _max - _min; \
    if (_max <= 0 || _min >= _lim) goto skip_lbl; \
    { register int _rem __asm__("$2"); _rem = _cap - _span; (flag) |= _rem; } \
} while (0)

#define CHECK_SCREEN_QUAD(ctx, flag, skip_lbl) do { \
    GTE_SWC2_V(12, (ctx)->u304.clip.v[2].sc.sxy); \
    GTE_SWC2_V(13, (ctx)->u304.clip.v[0].sc.sxy); \
    GTE_SWC2_V(14, (ctx)->u304.clip.v[3].sc.sxy); \
    CHECK_SCREEN_QUAD_NOSWC(ctx, flag, skip_lbl); \
} while (0)
#define CHECK_SCREEN_QUAD_NOSWC(ctx, flag, skip_lbl) do { \
    register int _min __asm__("$2"); \
    register int _a __asm__("$3"); \
    register int _b __asm__("$5"); \
    register int _max __asm__("$6"); \
    register int _c1 __asm__("$4"); \
    register int _c2 __asm__("$7"); \
    int _lim, _span, _cap; \
    _min = (ctx)->u304.clip.v[0].sc.s.sx; \
    _a = (ctx)->u304.clip.v[1].sc.s.sx; \
    _max = _min; \
    _c1 = _a < _min; _c2 = _min < _a; \
    if (_c1) _min = _a; \
    _b = (ctx)->u304.clip.v[2].sc.s.sx; \
    if (_c2) _max = _a; \
    _c1 = _b < _min; _c2 = _max < _b; \
    if (_c1) _min = _b; \
    _a = (ctx)->u304.clip.v[3].sc.s.sx; \
    if (_c2) _max = _b; \
    _c1 = _a < _min; _c2 = _max < _a; \
    if (_c1) _min = _a; \
    if (_c2) _max = _a; \
    _cap = 1023; \
    _lim = (ctx)->scr_w; \
    _span = _max - _min; \
    if (_max <= 0 || _min >= _lim) goto skip_lbl; \
    (flag) |= _cap - _span; \
    _min = (ctx)->u304.clip.v[0].sc.s.sy; \
    _a = (ctx)->u304.clip.v[1].sc.s.sy; \
    _max = _min; \
    _c1 = _a < _min; _c2 = _min < _a; \
    if (_c1) _min = _a; \
    _b = (ctx)->u304.clip.v[2].sc.s.sy; \
    if (_c2) _max = _a; \
    _c1 = _b < _min; _c2 = _max < _b; \
    if (_c1) _min = _b; \
    _a = (ctx)->u304.clip.v[3].sc.s.sy; \
    if (_c2) _max = _b; \
    _c1 = _a < _min; _c2 = _max < _a; \
    if (_c1) _min = _a; \
    if (_c2) _max = _a; \
    _cap = 511; \
    _lim = (ctx)->scr_h; \
    _span = _max - _min; \
    if (_max <= 0 || _min >= _lim) goto skip_lbl; \
    (flag) |= _cap - _span; \
} while (0)

#define ENV_PASS_TRI(ctx, pkt, ot, poly, w1, flag, count, w0, restore_lbl, after_clip_extra, after_unclip_extra) do { \
    register unsigned char *_p __asm__("$5"); \
    register SVECTOR *_norms __asm__("$4"); \
    SVECTOR *_np; \
    register unsigned int _w2 __asm__("$3"); \
    register unsigned int _rgb __asm__("$11"); \
    register unsigned int _ct __asm__("$3"); \
    register unsigned int _ct_hi __asm__("$4"); \
    register int _u0 __asm__("$9"); \
    register int _v0 __asm__("$10"); \
    register int _u1 __asm__("$6"); \
    register int _v1 __asm__("$7"); \
    register int _u2 __asm__("$2"); \
    register int _v2 __asm__("$3"); \
    GTE_SWC2_V(0, *(int *)&(ctx)->u304.clip.v[2].pos.vx); \
    GTE_SWC2_V(1, *(int *)&(ctx)->u304.clip.v[2].pos.vz); \
    GTE_SWC2_V(2, *(int *)&(ctx)->u304.clip.v[1].pos.vx); \
    GTE_SWC2_V(3, *(int *)&(ctx)->u304.clip.v[1].pos.vz); \
    if ((flag) < 0) { \
        GTE_SWC2_V(4, *(int *)&(ctx)->u304.clip.v[0].pos.vx); \
        GTE_SWC2_V(5, *(int *)&(ctx)->u304.clip.v[0].pos.vz); \
        GTE_SWC2_V(0, *(int *)&(ctx)->env_v[2].vx); \
        GTE_SWC2_V(1, *(int *)&(ctx)->env_v[2].vz); \
        GTE_SWC2_V(2, *(int *)&(ctx)->env_v[1].vx); \
        GTE_SWC2_V(3, *(int *)&(ctx)->env_v[1].vz); \
        GTE_SWC2_V(4, *(int *)&(ctx)->env_v[0].vx); \
        GTE_SWC2_V(5, *(int *)&(ctx)->env_v[0].vz); \
    } \
    _p = (pkt); \
    _norms = (ctx)->normals; \
    _w2 = *(unsigned int *)((poly) + 8); \
    GTE_LOAD_V0((SVECTOR *)((char *)_norms + (((w1) >> 6) & 0x1ff8))); \
    { register unsigned int _off __asm__("$2"); _off = ((w1) >> 16) & 0x1ff8; _np = (SVECTOR *)((char *)_norms + _off); } \
    GTE_ENV0(); \
    _rgb = (ctx)->env_rgb3; \
    GTE_LOAD_V1(_np); \
    GTE_MFC2(9, _u0); GTE_MFC2(10, _v0); \
    (pkt)[12] = _u0; (pkt)[13] = _v0; \
    GTE_ENV1(); \
    GTE_LOAD_V0((SVECTOR *)((char *)_norms + ((_w2 & 0x3ff) << 3))); \
    GTE_MFC2(9, _u1); GTE_MFC2(10, _v1); \
    (pkt)[20] = _u1; (pkt)[21] = _v1; \
    GTE_ENV0(); \
    _ct = (ctx)->env_clut_tp; \
    _ct_hi = _ct >> 16; \
    if ((flag) < 0) { \
        register int _env_clip_val __asm__("$2"); \
        _env_clip_val = 3; (ctx)->u184.clip_nverts = _env_clip_val; \
        _env_clip_val = (_u0 << 7) | 0x40; (ctx)->u304.clip.v[0].u = _env_clip_val; \
        _env_clip_val = (_v0 << 7) | 0x40; (ctx)->u304.clip.v[0].v = _env_clip_val; \
        _env_clip_val = (_u1 << 7) | 0x40; (ctx)->u304.clip.v[1].u = _env_clip_val; \
        _env_clip_val = (_v1 << 7) | 0x40; \
        (ctx)->clip_ot = (ot); \
        (ctx)->clip_pkt = (pkt); \
        (ctx)->clip_rgb = _rgb; \
        (ctx)->sub_ct.s.clut = _ct; \
        (ctx)->sub_ct.s.tpage = _ct_hi; \
        (ctx)->u304.clip.v[1].v = _env_clip_val; \
    } else { \
        *(unsigned int *)_p = 0x07000000; \
        *(unsigned int *)(_p + 4) = _rgb; \
        *(unsigned short *)(_p + 14) = _ct; \
        *(unsigned short *)(_p + 22) = _ct_hi; \
    } \
    GTE_MFC2(9, _u2); GTE_MFC2(10, _v2); \
    _p[28] = _u2; _p[29] = _v2; \
    if ((flag) < 0) { \
        int _ret; \
        register RenderCtx *_arg __asm__("$4"); \
        _arg = (ctx); \
        __asm__ volatile ("" : "=r"(_arg) : "0"(_arg)); \
        { register int _env_clip_val __asm__("$2"); _env_clip_val = (_u2 << 7) | 0x40; (ctx)->u304.clip.v[2].u = _env_clip_val; _env_clip_val = (_v2 << 7) | 0x40; (ctx)->u304.clip.v[2].v = _env_clip_val; } \
        (ctx)->save_count = (count); \
        (ctx)->save_w0 = (w0); \
        _ret = clip_poly_ft(_arg); \
        (pkt) = (ctx)->clip_pkt_out; \
        (count) = (ctx)->save_count; \
        (w0) = (ctx)->save_w0; \
        if (_ret == 0) goto restore_lbl; \
        (flag) = -1; \
        GTE_LWC2(0, *(int *)&(ctx)->env_v[2].vx); \
        GTE_LWC2(1, *(int *)&(ctx)->env_v[2].vz); \
        GTE_LWC2(2, *(int *)&(ctx)->env_v[1].vx); \
        GTE_LWC2(3, *(int *)&(ctx)->env_v[1].vz); \
        GTE_LWC2(4, *(int *)&(ctx)->env_v[0].vx); \
        GTE_LWC2(5, *(int *)&(ctx)->env_v[0].vz); \
        after_clip_extra; \
    } else { \
        GTE_SWC2_V(12, *(unsigned int *)(_p + 24)); \
        GTE_SWC2_V(13, *(unsigned int *)(_p + 16)); \
        GTE_SWC2_V(14, *(unsigned int *)(_p + 8)); \
        ADD_PRIM(ot, _p); \
        (pkt) = _p + 32; \
        after_unclip_extra; \
    } \
} while (0)

#define ENV_PASS_QUAD(ctx, pkt, ot, poly, w1, flag, count, w0, v0p, v1p, v2p, restore_lbl, after_clip_extra, after_unclip_extra, r_v0, r_v1, r_cthi) do { \
    register unsigned char *_p __asm__("$5"); \
    register SVECTOR *_norms __asm__("$3"); \
    SVECTOR *_np; \
    register unsigned int _w2 __asm__("$4"); \
    register unsigned int _rgb __asm__("$8"); \
    register unsigned int _ct __asm__("$3"); \
    register unsigned int _ct_hi __asm__(r_cthi); \
    register int _u0 __asm__("$11"); \
    register int _v0 __asm__(r_v0); \
    register int _u1 __asm__("$7"); \
    register int _v1 __asm__(r_v1); \
    register int _u2 __asm__("$4"); \
    register int _v2 __asm__("$6"); \
    register int _u3 __asm__("$2"); \
    register int _v3 __asm__("$3"); \
    GTE_SWC2_V(0, *(int *)&(ctx)->u304.clip.v[3].pos.vx); \
    GTE_SWC2_V(1, *(int *)&(ctx)->u304.clip.v[3].pos.vz); \
    GTE_SWC2_V(2, *(int *)&(ctx)->u304.clip.v[2].pos.vx); \
    GTE_SWC2_V(3, *(int *)&(ctx)->u304.clip.v[2].pos.vz); \
    if ((flag) < 0) { \
        GTE_SWC2_V(4, *(int *)&(ctx)->u304.clip.v[0].pos.vx); \
        GTE_SWC2_V(5, *(int *)&(ctx)->u304.clip.v[0].pos.vz); \
        GTE_SWC2_V(0, *(int *)&(ctx)->env_v[3].vx); \
        GTE_SWC2_V(1, *(int *)&(ctx)->env_v[3].vz); \
        GTE_SWC2_V(2, *(int *)&(ctx)->env_v[2].vx); \
        GTE_SWC2_V(3, *(int *)&(ctx)->env_v[2].vz); \
        GTE_SWC2_V(4, *(int *)&(ctx)->env_v[0].vx); \
        GTE_SWC2_V(5, *(int *)&(ctx)->env_v[0].vz); \
        *(int *)&(ctx)->env_v[1].vx = *(int *)&(ctx)->u304.clip.v[1].pos.vx; \
        *(int *)&(ctx)->env_v[1].vz = *(int *)&(ctx)->u304.clip.v[1].pos.vz; \
    } \
    _p = (pkt); \
    _norms = (ctx)->normals; \
    _w2 = *(unsigned int *)((poly) + 8); \
    GTE_LOAD_V0((SVECTOR *)((char *)_norms + (((w1) >> 6) & 0x1ff8))); \
    { register unsigned int _off __asm__("$2"); _off = ((w1) >> 16) & 0x1ff8; _np = (SVECTOR *)((char *)_norms + _off); } \
    GTE_ENV0(); \
    GTE_LOAD_V1(_np); \
    GTE_MFC2(9, _u0); GTE_MFC2(10, _v0); \
    (pkt)[12] = _u0; (pkt)[13] = _v0; \
    GTE_ENV1(); \
    GTE_LOAD_V0((SVECTOR *)((char *)_norms + ((_w2 & 0x3ff) << 3))); \
    GTE_MFC2(9, _u1); GTE_MFC2(10, _v1); \
    (pkt)[20] = _u1; (pkt)[21] = _v1; \
    GTE_ENV0(); \
    GTE_LOAD_V1((SVECTOR *)((char *)_norms + ((_w2 >> 7) & 0x1ff8))); \
    GTE_MFC2(9, _u2); GTE_MFC2(10, _v2); \
    (pkt)[36] = _u2; (pkt)[37] = _v2; \
    GTE_ENV1(); \
    _ct = (ctx)->env_clut_tp; \
    _rgb = (ctx)->env_rgb4; \
    _ct_hi = _ct >> 16; \
    if ((flag) < 0) { \
        register int _env_clip_val __asm__("$2"); \
        _env_clip_val = (_u0 << 7) | 0x40; (ctx)->u304.clip.v[0].u = _env_clip_val; \
        _env_clip_val = (_v0 << 7) | 0x40; (ctx)->u304.clip.v[0].v = _env_clip_val; \
        _env_clip_val = (_u1 << 7) | 0x40; (ctx)->u304.clip.v[1].u = _env_clip_val; \
        _env_clip_val = (_v1 << 7) | 0x40; (ctx)->u304.clip.v[1].v = _env_clip_val; \
        _env_clip_val = (_u2 << 7) | 0x40; (ctx)->u304.clip.v[2].u = _env_clip_val; \
        _env_clip_val = (_v2 << 7) | 0x40; (ctx)->u304.clip.v[2].v = _env_clip_val; \
        (ctx)->clip_ot = (ot); \
        (ctx)->clip_pkt = (pkt); \
        _env_clip_val = 4; (ctx)->u184.clip_nverts = _env_clip_val; \
        (ctx)->clip_rgb = _rgb; \
        (ctx)->sub_ct.s.clut = _ct; \
        (ctx)->sub_ct.s.tpage = _ct_hi; \
    } else { \
        *(unsigned int *)(_p + 4) = _rgb; \
        *(unsigned int *)_p = 0x09000000; \
        *(unsigned short *)(_p + 22) = _ct_hi; \
        *(unsigned short *)(_p + 14) = _ct; \
    } \
    GTE_MFC2(9, _u3); GTE_MFC2(10, _v3); \
    _p[28] = _u3; _p[29] = _v3; \
    if ((flag) < 0) { \
        int _ret; \
        register RenderCtx *_arg __asm__("$4"); \
        _arg = (ctx); \
        __asm__ volatile ("" : "=r"(_arg) : "0"(_arg)); \
        { register int _env_clip_val __asm__("$2"); _env_clip_val = (_u3 << 7) | 0x40; (ctx)->u304.clip.v[3].u = _env_clip_val; _env_clip_val = (_v3 << 7) | 0x40; (ctx)->u304.clip.v[3].v = _env_clip_val; } \
        (ctx)->poly_ptr = (poly); \
        (ctx)->save_count = (count); \
        (ctx)->save_w0 = (w0); \
        (ctx)->save_v0 = (v0p); \
        (ctx)->save_v1 = (v1p); \
        (ctx)->save_v2 = (v2p); \
        _ret = clip_poly_ft(_arg); \
        (pkt) = (ctx)->clip_pkt_out; \
        (poly) = (ctx)->poly_ptr; \
        (count) = (ctx)->save_count; \
        (w0) = (ctx)->save_w0; \
        (v0p) = (ctx)->save_v0; \
        (v1p) = (ctx)->save_v1; \
        (v2p) = (ctx)->save_v2; \
        if (_ret == 0) goto restore_lbl; \
        (flag) = -1; \
        GTE_LWC2(0, *(int *)&(ctx)->env_v[3].vx); \
        GTE_LWC2(1, *(int *)&(ctx)->env_v[3].vz); \
        GTE_LWC2(2, *(int *)&(ctx)->env_v[2].vx); \
        GTE_LWC2(3, *(int *)&(ctx)->env_v[2].vz); \
        GTE_LWC2(4, *(int *)&(ctx)->env_v[0].vx); \
        GTE_LWC2(5, *(int *)&(ctx)->env_v[0].vz); \
        { \
            int _s0 = *(int *)&(ctx)->env_v[1].vx; \
            int _s1 = *(int *)&(ctx)->env_v[1].vz; \
            after_clip_extra; \
            *(int *)&(ctx)->u304.clip.v[1].pos.vx = _s0; \
            *(int *)&(ctx)->u304.clip.v[1].pos.vz = _s1; \
        } \
    } else { \
        unsigned int env_sxy = (ctx)->saved_quad_sxy; \
        GTE_SWC2_V(12, *(unsigned int *)(_p + 32)); \
        GTE_SWC2_V(13, *(unsigned int *)(_p + 8)); \
        GTE_SWC2_V(14, *(unsigned int *)(_p + 24)); \
        *(unsigned int *)(_p + 16) = env_sxy; \
        ADD_PRIM(ot, _p); \
        (pkt) = _p + 40; \
        after_unclip_extra; \
    } \
} while (0)

void model_draw_clipped(ModelHeader *model, RenderCtx *ctx)
{
    {
        register unsigned char *p0 __asm__("$2");
        p0 = (unsigned char *)model->poly_stream;
        ctx->poly_ptr = p0;
        __asm__ volatile ("" : : "r"(p0) : "$23");
    }

    /* Loop 1: F3 */
    {
        register int count __asm__("$18");
        register unsigned char *poly __asm__("$19");
        count = model->num_f3;
        poly = ctx->poly_ptr;
        if (count != 0) {
            register unsigned int w0 __asm__("$13");
            register unsigned char *pkt __asm__("$8");
            register SVECTOR *verts __asm__("$3");
            register SVECTOR *v0 __asm__("$22");
            register SVECTOR *v1 __asm__("$21");
            register SVECTOR *v2 __asm__("$20");
            w0 = *(unsigned int *)poly;
            pkt = ctx->pkt;
            verts = ctx->verts;
            UNPACK_V0(v0, verts, w0);
            UNPACK_V1(v1, verts, w0);
            UNPACK_V2(v2, verts, w0);
            __asm__ ("" : "=r"(count) : "0"(count));
            while (count != 0) {
                register unsigned int cur_w0 __asm__("$15");
                register unsigned int w1 __asm__("$24");
                register unsigned int env_flag __asm__("$10");
                register unsigned int *ot __asm__("$17");
                register int shift __asm__("$10");
                register int flag __asm__("$12");
                register int sz1 __asm__("$2");
                register int sz2 __asm__("$6");
                register int sz3 __asm__("$7");
                register int near_z __asm__("$9");
                register int flip __asm__("$14");
                register int max_z __asm__("$4");
                register int opz __asm__("$11");
                register int zval __asm__("$9");
                register int cull __asm__("$4");
                register int c1 __asm__("$3");
                register int c2 __asm__("$5");
                
                GTE_LOAD_V012(v2, v1, v0);
                verts = ctx->verts;
                __asm__ volatile ("" : "=r"(verts) : "0"(verts));
                cur_w0 = w0;
                GTE_RTPT();
                w0 = *(unsigned int *)(poly + 16);
                w1 = *(unsigned int *)(poly + 4);
                UNPACK_V0(v0, verts, w0);
                UNPACK_V1(v1, verts, w0);
                UNPACK_V2(v2, verts, w0);
                ot = ctx->ot;
                shift = ctx->pos_shift;
                GTE_CFC2(31, flag);
                GTE_MFC2(17, sz1);
                GTE_MFC2(18, sz2);
                GTE_MFC2(19, sz3);
                near_z = ctx->near_z;
                flip = ctx->flip_cull;
                GTE_NCLIP();
                max_z = sz1;
                c1 = sz2 < max_z; c2 = max_z < sz2;
                if (c1) sz1 = sz2;
                if (c2) max_z = sz2;
                c1 = sz3 < sz1; c2 = max_z < sz3;
                if (c1) sz1 = sz3;
                count--;
                if (c2) max_z = sz3;
                GTE_MFC2(24, opz);
                if (flip != 0) opz = -opz;
                {
                    register int too_near __asm__("$3");
                    register int z_mode __asm__("$5");
                    too_near = max_z < near_z;
                    z_mode = w1 >> 31;
                    if (too_near) goto f3_next;
                    zval = sz1 << shift;
                    if (z_mode != 0) zval = max_z << shift;
                }
                cull = opz & (int)cur_w0;
                if (flag < 0) {
                    cull = 0;
                    if ((int)cur_w0 < 0) {
                        SAVE_V012_CLIP(ctx);
                        cull = clip_backface_test(ctx) ^ flip;
                    }
                }
                if (cull < 0) goto f3_next;
                zval >>= 13;
                {
                    register int zok __asm__("$3");
                    register unsigned int ot_off __asm__("$2");
                    env_flag = ctx->env_mask;
                    zok = zval < 4096;
                    env_flag &= cur_w0;
                    if (!zok) zval = 4095;
                    ot_off = zval << 2;
                    ot = (unsigned int *)((char *)ot + ot_off);
                }
                CHECK_SCREEN_TRI(ctx, flag, f3_next);
                if (env_flag != 0) {
                    ENV_PASS_TRI(ctx, pkt, ot, poly, w1, flag, count, w0, f3_restore, (void)0, (void)0);
                }
                GTE_LWC2(6, *(unsigned int *)(poly + 12));
                if (flag < 0) {
                    ctx->save_count = count;
                    ctx->save_w0 = w0;
                    ctx->clip_ot = ot;
                    ctx->clip_pkt = pkt;
                    ctx->u184.clip_nverts = 3;
                    SAVE_V012_CLIP(ctx);
                    GTE_SWC2_V(6, ctx->clip_rgb);
                    clip_poly_flat(ctx);
                    pkt = ctx->clip_pkt_out;
                    count = ctx->save_count;
                    w0 = ctx->save_w0;
                f3_restore:
                    restore_gte_env(ctx);
                } else {
                    *(unsigned int *)pkt = 0x04000000;
                    GTE_SWC2_V(14, *(unsigned int *)(pkt + 8));
                    GTE_SWC2_V(13, *(unsigned int *)(pkt + 12));
                    GTE_SWC2_V(12, *(unsigned int *)(pkt + 16));
                    GTE_SWC2_V(6, *(unsigned int *)(pkt + 4));
                    ADD_PRIM(ot, pkt);
                    pkt += 20;
                }
            f3_next:
                poly += 16;
            }
            model = ctx->model;
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    /* Loop 2: F4 */
    {
        register int count __asm__("$24");
        register unsigned char *poly __asm__("$17");
        count = model->num_f4;
        poly = ctx->poly_ptr;
        if (count != 0) {
            register unsigned char *pkt __asm__("$10");
            register unsigned int w0 __asm__("$15");
            register SVECTOR *verts __asm__("$7");
            register SVECTOR *v0 __asm__("$21");
            register SVECTOR *v1 __asm__("$20");
            register SVECTOR *v2 __asm__("$19");
            pkt = ctx->pkt;
            w0 = *(unsigned int *)poly;
            verts = ctx->verts;
            UNPACK_V0(v0, verts, w0);
            UNPACK_V1(v1, verts, w0);
            UNPACK_V2(v2, verts, w0);
            __asm__ ("" : "=r"(count) : "0"(count));
            while (count != 0) {
                register unsigned int cur_w0 __asm__("$18");
                register unsigned int w1 __asm__("$25");
                register unsigned int v3_0 __asm__("$3");
                register unsigned int v3_1 __asm__("$4");
                register unsigned int env_flag __asm__("$9");
                register unsigned int *ot __asm__("$22");
                register unsigned int *ot_e __asm__("$18");
                SVECTOR *v3;
                register int flag __asm__("$14");
                register int rtps_flag __asm__("$2");
                register int flip __asm__("$13");
                register int opz1 __asm__("$12");
                register int opz2 __asm__("$11");
                register int sz1 __asm__("$6");
                register int sz2 __asm__("$5");
                register int sz3 __asm__("$8");
                register int sz4 __asm__("$3");
                register int near_z __asm__("$11");
                register int shift __asm__("$9");
                register int max_z __asm__("$4");
                register int zval __asm__("$8");
                register int cull __asm__("$4");
                register int c1 __asm__("$2");
                register int c2 __asm__("$3");
                
                
                GTE_LOAD_V0(v1);
                GTE_LOAD_V1(v2);
                GTE_SWC2_V(0, *(int *)&ctx->u304.clip.v[1].pos.vx);
                GTE_SWC2_V(1, *(int *)&ctx->u304.clip.v[1].pos.vz);
                GTE_LOAD_V2(v0);
                verts = ctx->verts;
                __asm__ volatile ("" : "=r"(verts) : "0"(verts));
                cur_w0 = w0;
                GTE_RTPT();
                w1 = *(unsigned int *)(poly + 4);
                w0 = *(unsigned int *)(poly + 16);
                v3 = &verts[w1 & 0x1ff];
                v3_0 = *(unsigned int *)v3;
                v3_1 = *((unsigned int *)v3 + 1);
                GTE_SWC2_V(12, ctx->saved_quad_sxy);
                GTE_SWC2_V(12, ctx->u304.clip.v[1].sc.sxy);
                GTE_CFC2(31, flag);
                flip = ctx->flip_cull;
                ot = ctx->ot;
                GTE_NCLIP();
                UNPACK_V0(v0, verts, w0);
                UNPACK_V1(v1, verts, w0);
                __asm__ volatile (".set noreorder\n\tmtc2 %0, $0\n\tmtc2 %1, $1\n\t.set reorder" : : "r"(v3_0), "r"(v3_1));
                GTE_MFC2(24, opz1);
                GTE_MFC2(17, sz1);
                GTE_MFC2(18, sz2);
                GTE_MFC2(19, sz3);
                near_z = ctx->near_z;
                shift = ctx->pos_shift;
                GTE_RTPS();
                UNPACK_V2(v2, verts, w0);
                if (flip == 0) opz1 = -opz1;
                max_z = sz1;
                c1 = sz2 < max_z; c2 = max_z < sz2;
                if (c1) sz1 = sz2;
                if (c2) max_z = sz2;
                c1 = sz3 < sz1; c2 = max_z < sz3;
                if (c1) sz1 = sz3;
                count--;
                if (c2) max_z = sz3;
                GTE_CFC2(31, rtps_flag);
                GTE_MFC2(19, sz4);
                flag |= rtps_flag;
                c1 = max_z < sz4;
                GTE_NCLIP();
                {
                    register int c4 __asm__("$5");
                    register int too_near __asm__("$2");
                    register int z_mode __asm__("$3");
                    c4 = sz4 < sz1;
                    if (c1) max_z = sz4;
                    if (c4) sz1 = sz4;
                    too_near = max_z < near_z;
                    z_mode = w1 >> 31;
                    if (too_near) goto f4_next;
                    zval = sz1 << shift;
                    if (z_mode != 0) zval = max_z << shift;
                }
                GTE_MFC2(24, opz2);
                cull = (int)cur_w0 & opz1;
                if (flip != 0) opz2 = -opz2;
                cull &= opz2;
                if (flag < 0) {
                    cull = 0;
                    if ((int)cur_w0 < 0) {
                        GTE_SWC2_V(2, *(int *)&ctx->u304.clip.v[2].pos.vx);
                        GTE_SWC2_V(3, *(int *)&ctx->u304.clip.v[2].pos.vz);
                        GTE_SWC2_V(4, *(int *)&ctx->u304.clip.v[0].pos.vx);
                        GTE_SWC2_V(5, *(int *)&ctx->u304.clip.v[0].pos.vz);
                        cull = clip_backface_test(ctx) ^ flip;
                    }
                }
                if (cull < 0) goto f4_next;
                zval >>= 13;
                {
                    register int zok __asm__("$2");
                    register unsigned int ot_off __asm__("$2");
                    env_flag = ctx->env_mask;
                    zok = zval < 4096;
                    env_flag &= cur_w0;
                    if (!zok) zval = 4095;
                    ot_off = zval << 2;
                    ot_e = (unsigned int *)((char *)ot + ot_off);
                }
                CHECK_SCREEN_QUAD(ctx, flag, f4_next);
                if (env_flag != 0) {
                    ENV_PASS_QUAD(ctx, pkt, ot_e, poly, w1, flag, count, w0, v0, v1, v2, f4_restore, (void)0, (void)0, "$12", "$9", "$13");
                }
                GTE_LWC2(6, *(unsigned int *)(poly + 12));
                if (flag < 0) {
                    ctx->poly_ptr = poly;
                    ctx->save_count = count;
                    ctx->save_w0 = w0;
                    ctx->save_v0 = v0;
                    ctx->save_v1 = v1;
                    ctx->save_v2 = v2;
                    ctx->clip_ot = ot_e;
                    ctx->clip_pkt = pkt;
                    ctx->u184.clip_nverts = 4;
                    SAVE_V012_QUAD_CLIP(ctx);
                    GTE_SWC2_V(6, ctx->clip_rgb);
                    clip_poly_flat(ctx);
                    pkt = ctx->clip_pkt_out;
                    poly = ctx->poly_ptr;
                    count = ctx->save_count;
                    w0 = ctx->save_w0;
                    v0 = ctx->save_v0;
                    v1 = ctx->save_v1;
                    v2 = ctx->save_v2;
                f4_restore:
                    restore_gte_env(ctx);
                } else {
                    unsigned int quad_sxy;
                    *(unsigned int *)pkt = 0x05000000;
                    quad_sxy = ctx->saved_quad_sxy;
                    GTE_SWC2_V(12, *(unsigned int *)(pkt + 20));
                    GTE_SWC2_V(13, *(unsigned int *)(pkt + 8));
                    GTE_SWC2_V(14, *(unsigned int *)(pkt + 16));
                    *(unsigned int *)(pkt + 12) = quad_sxy;
                    GTE_SWC2_V(6, *(unsigned int *)(pkt + 4));
                    ADD_PRIM(ot_e, pkt);
                    pkt += 24;
                }
            f4_next:
                poly += 16;
            }
            model = ctx->model;
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    /* Loop 3: G3 */
    {
        register int count __asm__("$24");
        register unsigned char *poly __asm__("$18");
        count = model->num_g3;
        poly = ctx->poly_ptr;
        if (count != 0) {
            register unsigned int w0 __asm__("$13");
            register unsigned char *pkt __asm__("$8");
            register SVECTOR *verts __asm__("$3");
            register SVECTOR *v0 __asm__("$21");
            register SVECTOR *v1 __asm__("$20");
            register SVECTOR *v2 __asm__("$19");
            w0 = *(unsigned int *)poly;
            pkt = ctx->pkt;
            verts = ctx->verts;
            UNPACK_V0(v0, verts, w0);
            UNPACK_V1(v1, verts, w0);
            UNPACK_V2(v2, verts, w0);
            __asm__ ("" : "=r"(count) : "0"(count));
            while (count != 0) {
                register unsigned int cur_w0 __asm__("$15");
                register unsigned int w1 __asm__("$25");
                register unsigned int env_flag __asm__("$10");
                register unsigned int *ot __asm__("$17");
                register int shift __asm__("$10");
                register int flag __asm__("$12");
                register int sz1 __asm__("$2");
                register int sz2 __asm__("$6");
                register int sz3 __asm__("$7");
                register int near_z __asm__("$9");
                register int flip __asm__("$14");
                register int max_z __asm__("$4");
                register int opz __asm__("$11");
                register int zval __asm__("$9");
                register int cull __asm__("$4");
                register int c1 __asm__("$3");
                register int c2 __asm__("$5");
                
                GTE_LOAD_V012(v2, v1, v0);
                verts = ctx->verts;
                __asm__ volatile ("" : "=r"(verts) : "0"(verts));
                cur_w0 = w0;
                GTE_RTPT();
                w0 = *(unsigned int *)(poly + 24);
                w1 = *(unsigned int *)(poly + 4);
                UNPACK_V0(v0, verts, w0);
                UNPACK_V1(v1, verts, w0);
                UNPACK_V2(v2, verts, w0);
                ot = ctx->ot;
                shift = ctx->pos_shift;
                GTE_CFC2(31, flag);
                GTE_MFC2(17, sz1);
                GTE_MFC2(18, sz2);
                GTE_MFC2(19, sz3);
                near_z = ctx->near_z;
                flip = ctx->flip_cull;
                GTE_NCLIP();
                max_z = sz1;
                c1 = sz2 < max_z; c2 = max_z < sz2;
                if (c1) sz1 = sz2;
                if (c2) max_z = sz2;
                c1 = sz3 < sz1; c2 = max_z < sz3;
                if (c1) sz1 = sz3;
                count--;
                if (c2) max_z = sz3;
                GTE_MFC2(24, opz);
                if (flip != 0) opz = -opz;
                {
                    register int too_near __asm__("$3");
                    register int z_mode __asm__("$5");
                    too_near = max_z < near_z;
                    z_mode = w1 >> 31;
                    if (too_near) goto g3_next;
                    zval = sz1 << shift;
                    if (z_mode != 0) zval = max_z << shift;
                }
                cull = opz & (int)cur_w0;
                if (flag < 0) {
                    cull = 0;
                    if ((int)cur_w0 < 0) {
                        SAVE_V012_CLIP(ctx);
                        cull = clip_backface_test(ctx) ^ flip;
                    }
                }
                if (cull < 0) goto g3_next;
                zval >>= 13;
                {
                    register int zok __asm__("$3");
                    register unsigned int ot_off __asm__("$2");
                    env_flag = ctx->env_mask;
                    zok = zval < 4096;
                    env_flag &= cur_w0;
                    if (!zok) zval = 4095;
                    ot_off = zval << 2;
                    ot = (unsigned int *)((char *)ot + ot_off);
                }
                CHECK_SCREEN_TRI(ctx, flag, g3_next);
                if (env_flag != 0) {
                    ENV_PASS_TRI(ctx, pkt, ot, poly, w1, flag, count, w0, g3_restore, (void)0, (void)0);
                }
                GTE_LWC2(6, *(unsigned int *)(poly + 12));
                GTE_LWC2(20, *(unsigned int *)(poly + 16));
                GTE_LWC2(21, *(unsigned int *)(poly + 20));
                if (flag < 0) {
                    ctx->save_count = count;
                    ctx->save_w0 = w0;
                    ctx->clip_ot = ot;
                    ctx->clip_pkt = pkt;
                    ctx->u184.clip_nverts = 3;
                    SAVE_V012_CLIP(ctx);
                    GTE_SWC2_V(6, ctx->clip_rgb);
                    GTE_SWC2_V(6, ctx->u304.clip.v[0].rgb);
                    GTE_SWC2_V(20, ctx->u304.clip.v[1].rgb);
                    GTE_SWC2_V(21, ctx->u304.clip.v[2].rgb);
                    clip_poly_g(ctx);
                    pkt = ctx->clip_pkt_out;
                    count = ctx->save_count;
                    w0 = ctx->save_w0;
                g3_restore:
                    restore_gte_env(ctx);
                } else {
                    *(unsigned int *)pkt = 0x06000000;
                    GTE_SWC2_V(14, *(unsigned int *)(pkt + 8));
                    GTE_SWC2_V(13, *(unsigned int *)(pkt + 16));
                    GTE_SWC2_V(12, *(unsigned int *)(pkt + 24));
                    GTE_SWC2_V(6, *(unsigned int *)(pkt + 4));
                    GTE_SWC2_V(20, *(unsigned int *)(pkt + 12));
                    GTE_SWC2_V(21, *(unsigned int *)(pkt + 20));
                    ADD_PRIM(ot, pkt);
                    pkt += 28;
                }
            g3_next:
                poly += 24;
            }
            model = ctx->model;
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    /* Loop 4: G4 */
    {
        register int count __asm__("$24");
        register unsigned char *poly __asm__("$15");
        count = model->num_g4;
        poly = ctx->poly_ptr;
        if (count != 0) {
            register unsigned char *pkt __asm__("$9");
            register unsigned int w0 __asm__("$17");
            register SVECTOR *verts __asm__("$7");
            register SVECTOR *v0 __asm__("$21");
            register SVECTOR *v1 __asm__("$20");
            register SVECTOR *v2 __asm__("$19");
            pkt = ctx->pkt;
            w0 = *(unsigned int *)poly;
            verts = ctx->verts;
            UNPACK_V0(v0, verts, w0);
            UNPACK_V1(v1, verts, w0);
            UNPACK_V2(v2, verts, w0);
            __asm__ ("" : "=r"(count) : "0"(count));
            while (count != 0) {
                register unsigned int cur_w0 __asm__("$18");
                register unsigned int w1 __asm__("$25");
                register unsigned int v3_0 __asm__("$3");
                register unsigned int v3_1 __asm__("$4");
                register unsigned int env_flag __asm__("$10");
                register unsigned int *ot __asm__("$22");
                register unsigned int *ot_e __asm__("$18");
                SVECTOR *v3;
                register int flag __asm__("$14");
                register int rtps_flag __asm__("$2");
                register int flip __asm__("$13");
                register int opz1 __asm__("$12");
                register int opz2 __asm__("$11");
                register int sz1 __asm__("$6");
                register int sz2 __asm__("$5");
                register int sz3 __asm__("$8");
                register int sz4 __asm__("$3");
                register int near_z __asm__("$11");
                register int shift __asm__("$10");
                register int max_z __asm__("$4");
                register int zval __asm__("$8");
                register int cull __asm__("$4");
                register int c1 __asm__("$2");
                register int c2 __asm__("$3");
                
                
                GTE_LOAD_V0(v1);
                GTE_LOAD_V1(v2);
                GTE_SWC2_V(0, *(int *)&ctx->u304.clip.v[1].pos.vx);
                GTE_SWC2_V(1, *(int *)&ctx->u304.clip.v[1].pos.vz);
                GTE_LOAD_V2(v0);
                verts = ctx->verts;
                __asm__ volatile ("" : "=r"(verts) : "0"(verts));
                cur_w0 = w0;
                GTE_RTPT();
                w1 = *(unsigned int *)(poly + 4);
                w0 = *(unsigned int *)(poly + 28);
                v3 = &verts[w1 & 0x1ff];
                v3_0 = *(unsigned int *)v3;
                v3_1 = *((unsigned int *)v3 + 1);
                GTE_SWC2_V(12, ctx->saved_quad_sxy);
                GTE_SWC2_V(12, ctx->u304.clip.v[1].sc.sxy);
                GTE_CFC2(31, flag);
                flip = ctx->flip_cull;
                ot = ctx->ot;
                GTE_NCLIP();
                UNPACK_V0(v0, verts, w0);
                UNPACK_V1(v1, verts, w0);
                __asm__ volatile (".set noreorder\n\tmtc2 %0, $0\n\tmtc2 %1, $1\n\t.set reorder" : : "r"(v3_0), "r"(v3_1));
                GTE_MFC2(24, opz1);
                GTE_MFC2(17, sz1);
                GTE_MFC2(18, sz2);
                GTE_MFC2(19, sz3);
                near_z = ctx->near_z;
                shift = ctx->pos_shift;
                GTE_RTPS();
                UNPACK_V2(v2, verts, w0);
                if (flip == 0) opz1 = -opz1;
                max_z = sz1;
                c1 = sz2 < max_z; c2 = max_z < sz2;
                if (c1) sz1 = sz2;
                if (c2) max_z = sz2;
                c1 = sz3 < sz1; c2 = max_z < sz3;
                if (c1) sz1 = sz3;
                count--;
                if (c2) max_z = sz3;
                GTE_CFC2(31, rtps_flag);
                GTE_MFC2(19, sz4);
                flag |= rtps_flag;
                c1 = max_z < sz4;
                GTE_NCLIP();
                {
                    register int c4 __asm__("$5");
                    register int too_near __asm__("$2");
                    register int z_mode __asm__("$3");
                    c4 = sz4 < sz1;
                    if (c1) max_z = sz4;
                    if (c4) sz1 = sz4;
                    too_near = max_z < near_z;
                    z_mode = w1 >> 31;
                    if (too_near) goto g4_next;
                    zval = sz1 << shift;
                    if (z_mode != 0) zval = max_z << shift;
                }
                GTE_MFC2(24, opz2);
                cull = (int)cur_w0 & opz1;
                if (flip != 0) opz2 = -opz2;
                cull &= opz2;
                if (flag < 0) {
                    cull = 0;
                    if ((int)cur_w0 < 0) {
                        GTE_SWC2_V(2, *(int *)&ctx->u304.clip.v[2].pos.vx);
                        GTE_SWC2_V(3, *(int *)&ctx->u304.clip.v[2].pos.vz);
                        GTE_SWC2_V(4, *(int *)&ctx->u304.clip.v[0].pos.vx);
                        GTE_SWC2_V(5, *(int *)&ctx->u304.clip.v[0].pos.vz);
                        cull = clip_backface_test(ctx) ^ flip;
                    }
                }
                if (cull < 0) goto g4_next;
                zval >>= 13;
                {
                    register int zok __asm__("$2");
                    register unsigned int ot_off __asm__("$2");
                    env_flag = ctx->env_mask;
                    zok = zval < 4096;
                    env_flag &= cur_w0;
                    if (!zok) zval = 4095;
                    ot_off = zval << 2;
                    ot_e = (unsigned int *)((char *)ot + ot_off);
                }
                CHECK_SCREEN_QUAD(ctx, flag, g4_next);
                if (env_flag != 0) {
                    ENV_PASS_QUAD(ctx, pkt, ot_e, poly, w1, flag, count, w0, v0, v1, v2, g4_restore, (void)0, (void)0, "$12", "$10", "$13");
                }
                GTE_LWC2(6, *(unsigned int *)(poly + 12));
                GTE_LWC2(20, *(unsigned int *)(poly + 16));
                GTE_LWC2(21, *(unsigned int *)(poly + 20));
                GTE_LWC2(22, *(unsigned int *)(poly + 24));
                if (flag < 0) {
                    ctx->poly_ptr = poly;
                    ctx->save_count = count;
                    ctx->save_w0 = w0;
                    ctx->save_v0 = v0;
                    ctx->save_v1 = v1;
                    ctx->save_v2 = v2;
                    ctx->clip_ot = ot_e;
                    ctx->clip_pkt = pkt;
                    ctx->u184.clip_nverts = 4;
                    SAVE_V012_QUAD_CLIP(ctx);
                    GTE_SWC2_V(6, ctx->clip_rgb);
                    GTE_SWC2_V(6, ctx->u304.clip.v[0].rgb);
                    GTE_SWC2_V(20, ctx->u304.clip.v[1].rgb);
                    GTE_SWC2_V(21, ctx->u304.clip.v[2].rgb);
                    GTE_SWC2_V(22, ctx->u304.clip.v[3].rgb);
                    clip_poly_g(ctx);
                    pkt = ctx->clip_pkt_out;
                    poly = ctx->poly_ptr;
                    count = ctx->save_count;
                    w0 = ctx->save_w0;
                    v0 = ctx->save_v0;
                    v1 = ctx->save_v1;
                    v2 = ctx->save_v2;
                g4_restore:
                    restore_gte_env(ctx);
                } else {
                    unsigned int quad_sxy;
                    *(unsigned int *)pkt = 0x08000000;
                    quad_sxy = ctx->saved_quad_sxy;
                    GTE_SWC2_V(12, *(unsigned int *)(pkt + 32));
                    GTE_SWC2_V(13, *(unsigned int *)(pkt + 8));
                    GTE_SWC2_V(14, *(unsigned int *)(pkt + 24));
                    *(unsigned int *)(pkt + 16) = quad_sxy;
                    GTE_SWC2_V(6, *(unsigned int *)(pkt + 4));
                    GTE_SWC2_V(20, *(unsigned int *)(pkt + 12));
                    GTE_SWC2_V(21, *(unsigned int *)(pkt + 28));
                    GTE_SWC2_V(22, *(unsigned int *)(pkt + 20));
                    ADD_PRIM(ot_e, pkt);
                    pkt += 36;
                }
            g4_next:
                poly += 28;
            }
            model = ctx->model;
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    /* Loop 5: FT3 with clipped subdivision */
    {
        register int count __asm__("$18");
        register unsigned char *poly __asm__("$19");
        count = model->num_ft3;
        poly = ctx->poly_ptr;
        if (count != 0) {
            register unsigned int w0 __asm__("$14");
            register unsigned char *pkt __asm__("$8");
            register SVECTOR *verts __asm__("$3");
            register SVECTOR *v0 __asm__("$22");
            register SVECTOR *v1 __asm__("$21");
            register SVECTOR *v2 __asm__("$20");
            w0 = *(unsigned int *)poly;
            pkt = ctx->pkt;
            verts = ctx->verts;
            UNPACK_V0(v0, verts, w0);
            UNPACK_V1(v1, verts, w0);
            UNPACK_V2(v2, verts, w0);
            __asm__ ("" : "=r"(count) : "0"(count));
            while (count != 0) {
                register unsigned int cur_w0 __asm__("$15");
                register unsigned int w1 __asm__("$24");
                register unsigned int env_flag __asm__("$10");
                register unsigned int *ot __asm__("$17");
                register int shift __asm__("$10");
                register int flag __asm__("$12");
                register int sz1 __asm__("$2");
                register int sz2 __asm__("$6");
                register int sz3 __asm__("$7");
                register int near_z __asm__("$9");
                register int flip __asm__("$11");
                register int max_z __asm__("$4");
                register int opz __asm__("$13");
                register int zval __asm__("$9");
                register int cull __asm__("$4");
                register int c1 __asm__("$3");
                register int c2 __asm__("$5");
                GTE_LOAD_V012(v2, v1, v0);
                verts = ctx->verts;
                __asm__ volatile ("" : "=r"(verts) : "0"(verts));
                cur_w0 = w0;
                GTE_RTPT();
                w0 = *(unsigned int *)(poly + 28);
                w1 = *(unsigned int *)(poly + 4);
                UNPACK_V0(v0, verts, w0);
                UNPACK_V1(v1, verts, w0);
                UNPACK_V2(v2, verts, w0);
                ot = ctx->ot;
                shift = ctx->pos_shift;
                GTE_CFC2(31, flag);
                GTE_MFC2(17, sz1);
                GTE_MFC2(18, sz2);
                GTE_MFC2(19, sz3);
                near_z = ctx->near_z;
                flip = ctx->flip_cull;
                GTE_NCLIP();
                max_z = sz1;
                c1 = sz2 < max_z; c2 = max_z < sz2;
                if (c1) sz1 = sz2;
                if (c2) max_z = sz2;
                c1 = sz3 < sz1; c2 = max_z < sz3;
                if (c1) sz1 = sz3;
                count--;
                if (c2) max_z = sz3;
                GTE_MFC2(24, opz);
                if (flip != 0) opz = -opz;
                {
                    register int too_near __asm__("$3");
                    register int z_mode __asm__("$5");
                    too_near = max_z < near_z;
                    z_mode = w1 >> 31;
                    if (too_near) goto ft3_next;
                    zval = sz1 << shift;
                    if (z_mode != 0) zval = max_z << shift;
                }
                cull = opz & (int)cur_w0;
                if (flag < 0) {
                    cull = 0;
                    if ((int)cur_w0 < 0) {
                        SAVE_V012_CLIP(ctx);
                        cull = clip_backface_test(ctx) ^ flip;
                    }
                }
                if (cull < 0) goto ft3_next;
                zval >>= 13;
                {
                    register int zok __asm__("$3");
                    register unsigned int ot_off __asm__("$2");
                    env_flag = ctx->env_mask;
                    zok = zval < 4096;
                    if (opz < 0) opz = -opz;
                    env_flag &= cur_w0;
                    if (!zok) zval = 4095;
                    ot_off = zval << 2;
                    ot = (unsigned int *)((char *)ot + ot_off);
                }
                CHECK_SCREEN_TRI(ctx, flag, ft3_next);
                if (env_flag != 0) {
                    ENV_PASS_TRI(ctx, pkt, ot, poly, w1, flag, count, w0, ft3_restore,
                        opz = 800,
                        do {
                            GTE_LWC2(0, *(int *)&ctx->u304.clip.v[2].pos.vx);
                            GTE_LWC2(1, *(int *)&ctx->u304.clip.v[2].pos.vz);
                            GTE_LWC2(2, *(int *)&ctx->u304.clip.v[1].pos.vx);
                            GTE_LWC2(3, *(int *)&ctx->u304.clip.v[1].pos.vz);
                        } while (0));
                }
                {
                    register unsigned int r_uv0 __asm__("$3");
                    register unsigned int r_base __asm__("$2");
                    register unsigned int r_uv1 __asm__("$4");
                    register unsigned int r_uv2 __asm__("$5");
                    register int small __asm__("$2");
                    GTE_LWC2(6, *(unsigned int *)(poly + 12));
                    r_uv0 = *(unsigned int *)(poly + 16);
                    r_base = ctx->uv_clut_base;
                    r_uv1 = *(unsigned int *)(poly + 20);
                    r_uv2 = *(unsigned int *)(poly + 24);
                    r_uv0 += r_base;
                    __asm__ volatile ("" : "=r"(r_uv0), "=r"(r_uv1), "=r"(r_uv2) : "0"(r_uv0), "1"(r_uv1), "2"(r_uv2));
                    small = opz < 800;
                    if (!small) flag = -1;
                    if (flag < 0) {
                        register int depth __asm__("$14");
                        register int i __asm__("$6");
                        register SubVert **stk __asm__("$12");
                        register SubVert *vp __asm__("$9");
                        register SubVert *c0 __asm__("$8");
                        register SubVert *c1p __asm__("$11");
                        register SubVert *c2p __asm__("$10");
                        ctx->sub_max_d = 5;
                        ctx->save_count = count;
                        ctx->save_w0 = w0;
                        ctx->clip_ot = ot;
                        ctx->clip_pkt = pkt;
                        ctx->u184.sub_thresh = 1152;
                        GTE_SWC2_V(6, ctx->clip_rgb);
                        ctx->sub_ct.clut_tp = r_uv1;
                        SWL_OFF(r_uv0, ctx, 165);
                        GTE_SWC2_V(0, *(int *)&ctx->u304.sub_verts[2].pos.vx);
                        GTE_SWC2_V(1, *(int *)&ctx->u304.sub_verts[2].pos.vz);
                        GTE_SWC2_V(2, *(int *)&ctx->u304.sub_verts[1].pos.vx);
                        GTE_SWC2_V(3, *(int *)&ctx->u304.sub_verts[1].pos.vz);
                        GTE_SWC2_V(4, *(int *)&ctx->u304.sub_verts[0].pos.vx);
                        GTE_SWC2_V(5, *(int *)&ctx->u304.sub_verts[0].pos.vz);
                        *(unsigned short *)&ctx->u304.sub_verts[0].u = r_uv0;
                        *(unsigned short *)&ctx->u304.sub_verts[1].u = r_uv1;
                        *(unsigned short *)&ctx->u304.sub_verts[2].u = r_uv2;

                        {
                            register int all_and __asm__("$7");
                            register int zmax __asm__("$8");
                            register int zmin __asm__("$10");
                            register int n_near __asm__("$13");
                            register int sw __asm__("$14");
                            register int sh __asm__("$12");
                            register int j __asm__("$6");
                            GTE_LWC2(0, *(int *)&ctx->u304.sub_verts[0].pos.vx);
                            GTE_LWC2(1, *(int *)&ctx->u304.sub_verts[0].pos.vz);
                            all_and = 0xffff;
                            vp = &ctx->u304.sub_verts[0];
                            GTE_RTPS();
                            zmax = 0;
                            zmin = 0;
                            n_near = ctx->near_z;
                            sw = ctx->scr_w;
                            sh = ctx->scr_h;
                            {
                                unsigned char *hd = ctx->clip_pkt;
                                ctx->sub_stack[1] = &ctx->u304.sub_verts[1];
                                ctx->sub_stack[2] = &ctx->u304.sub_verts[2];
                                ctx->sub_stack[0] = vp;
                                ctx->sub_tail = hd;
                                ctx->clip_pkt_out = hd;
                                ctx->sub_rgb1 = ctx->clip_rgb | 0x08000000;
                            }
                            j = 3;
                            do {
                                register int gflag __asm__("$11");
                                register int vz __asm__("$5");
                                register int sx __asm__("$2");
                                register int sy __asm__("$4");
                                register int cf __asm__("$3");
                                register int bx __asm__("$2");
                                register int by __asm__("$2");
                                GTE_CFC2(31, gflag);
                                GTE_MFC2(11, vz);
                                GTE_SWC2_V(14, vp->sc.sxy);
                                GTE_LWC2(0, *(int *)&vp[1].pos.vx);
                                GTE_LWC2(1, *(int *)&vp[1].pos.vz);
                                sx = vp->sc.s.sx;
                                sy = vp->sc.s.sy;
                                GTE_RTPS();
                                j--;
                                cf = (vz < n_near);
                                if (sx < 0) cf |= 2;
                                bx = sw < sx;
                                cf |= bx << 2;
                                if (sy < 0) cf |= 8;
                                by = sh < sy;
                                cf |= by << 4;
                                if (gflag < 0) cf |= 0x20;
                                {
                                    register unsigned short cfs __asm__("$2");
                                    cfs = cf;
                                    __asm__ volatile ("" : "=r"(cfs) : "0"(cfs));
                                    vp->clip_flags = cfs;
                                    cf = cfs;
                                }
                                {
                                    register int cz1 __asm__("$2");
                                    register int cz2 __asm__("$2");
                                    cz1 = vz < zmin;
                                    if (cz1) zmin = vz;
                                    cz2 = zmax < vz;
                                    all_and &= cf;
                                    if (cz2) zmax = vz;
                                }
                                vp++;
                            } while (j != 0);
                            {
                                register int md __asm__("$6");
                                md = ctx->sub_max_d;
                                depth = 0;
                                {
                                    register int chk __asm__("$2");
                                    chk = all_and & 0x1f;
                                    if (chk != 0) goto ft3_sub_reload;
                                    chk = zmax - zmin;
                                    chk >>= md + 1;
                                    chk = zmax - chk;
                                    chk = chk < n_near;
                                    if (chk != 0) goto ft3_sub_reload;
                                }
                            }
                        }
                        stk = ctx->sub_stack;

                    ft3_sub_top:
                        {
                            register SubVert *p0 __asm__("$6");
                            register SubVert *p1 __asm__("$7");
                            register SubVert *p2 __asm__("$8");
                            register int a __asm__("$5");
                            register int b __asm__("$3");
                            register int c __asm__("$4");
                            register int ab __asm__("$2");
                            register int bc __asm__("$3");
                            register int ca __asm__("$4");
                            register int sw __asm__("$11");
                            register int sh __asm__("$10");
                            register int n_near __asm__("$8");
                            register int j __asm__("$6");
                            p0 = stk[0];
                            p1 = stk[1];
                            p2 = stk[2];
                            a = p0->pos.vx; b = p1->pos.vx; c = p2->pos.vx;
                            ab = (a + b) >> 1; bc = (b + c) >> 1; ca = (c + a) >> 1;
                            vp[0].pos.vx = ab; vp[1].pos.vx = bc; vp[2].pos.vx = ca;
                            a = p0->pos.vy; b = p1->pos.vy; c = p2->pos.vy;
                            ab = (a + b) >> 1; bc = (b + c) >> 1; ca = (c + a) >> 1;
                            vp[0].pos.vy = ab; vp[1].pos.vy = bc; vp[2].pos.vy = ca;
                            a = p0->pos.vz; b = p1->pos.vz; c = p2->pos.vz;
                            ab = (a + b) >> 1; bc = (b + c) >> 1; ca = (c + a) >> 1;
                            vp[0].pos.vz = ab; vp[1].pos.vz = bc; vp[2].pos.vz = ca;
                            GTE_LWC2(0, *(int *)&vp[0].pos.vx);
                            GTE_LWC2(1, *(int *)&vp[0].pos.vz);
                            sw = ctx->scr_w;
                            sh = ctx->scr_h;
                            GTE_RTPS();
                            a = p0->u; b = p1->u; c = p2->u;
                            ab = (a + b) >> 1; bc = (b + c) >> 1; ca = (c + a) >> 1;
                            vp[0].u = ab; vp[1].u = bc; vp[2].u = ca;
                            a = p0->v; b = p1->v; c = p2->v;
                            ab = (a + b) >> 1; bc = (b + c) >> 1; ca = (c + a) >> 1;
                            vp[0].v = ab; vp[1].v = bc; vp[2].v = ca;
                            n_near = ctx->near_z;
                            j = 3;
                            do {
                                register int gflag __asm__("$7");
                                register int sz __asm__("$2");
                                register int sx __asm__("$4");
                                register int sy __asm__("$5");
                                register int cf __asm__("$3");
                                register int bx __asm__("$2");
                                register int by __asm__("$2");
                                GTE_CFC2(31, gflag);
                                GTE_MFC2(19, sz);
                                GTE_SWC2_V(14, vp->sc.sxy);
                                GTE_LWC2(0, *(int *)&vp[1].pos.vx);
                                GTE_LWC2(1, *(int *)&vp[1].pos.vz);
                                sx = vp->sc.s.sx;
                                sy = vp->sc.s.sy;
                                GTE_RTPS();
                                j--;
                                cf = (sz < n_near);
                                if (sx < 0) cf |= 2;
                                bx = sw < sx;
                                cf |= bx << 2;
                                if (sy < 0) cf |= 8;
                                by = sh < sy;
                                cf |= by << 4;
                                if (gflag < 0) cf |= 0x20;
                                vp->clip_flags = cf;
                                vp++;
                            } while (j != 0);
                            vp -= 3;
                        }
                        {
                            register unsigned char *cp __asm__("$5");
                            register int ft3_words __asm__("$17");
                            register unsigned int rgb __asm__("$15");
                            register unsigned int clut __asm__("$13");
                            register unsigned int tpage __asm__("$11");
                            register int ti __asm__("$10");
                            register int prev __asm__("$3");
                            cp = ctx->clip_pkt_out;
                            __asm__ volatile ("" : "=r"(cp) : "0"(cp));
                            ft3_words = 7;
                            __asm__ volatile ("" : "=r"(ft3_words) : "0"(ft3_words));
                            rgb = ctx->clip_rgb;
                            __asm__ volatile ("" : "=r"(rgb) : "0"(rgb));
                            LWL_OFF(clut, ctx, 165);
                            tpage = ctx->sub_ct.clut_tp;
                            __asm__ volatile ("" : "=r"(tpage) : "0"(tpage));
                            ti = 2;
                            prev = 1;
                            do {
                                SubVert *va = stk[ti];
                                SubVert *vm, *vb;
                                if (prev < 0) prev = 2;
                                {
                                    register unsigned int _vmo __asm__("$2");
                                    _vmo = prev << 4;
                                    vm = (SubVert *)((char *)vp + _vmo);
                                }
                                {
                                    register unsigned int _vbo __asm__("$2");
                                    _vbo = prev << 2;
                                    vb = *(SubVert **)(_vbo + (unsigned int)stk);
                                }
                                ti--;
                                if (((va->clip_flags | vm->clip_flags | vb->clip_flags) & 0x20) == 0) {
                                    int area;
                                    unsigned int uv_c, nsh;
                                    register unsigned char *np __asm__("$3");
                                    GTE_LWC2(12, va->sc.sxy);
                                    GTE_LWC2(13, vm->sc.sxy);
                                    GTE_LWC2(14, vb->sc.sxy);
                                    cp[3] = ft3_words;
                                    LWR_NEW(uv_c, vb, 2);
                                    GTE_NCLIP();
                                    LWR_OFF(clut, va, 2);
                                    *(unsigned int *)(cp + 28) = uv_c;
                                    LWR_OFF(tpage, vm, 2);
                                    *(unsigned int *)(cp + 12) = clut;
                                    *(unsigned int *)(cp + 20) = tpage;
                                    np = cp + 32;
                                    nsh = (unsigned int)np << 8;
                                    SWL_OFF(nsh, cp, 2);
                                    GTE_MFC2(24, area);
                                    GTE_SWC2(12, *(unsigned int *)(cp + 8));
                                    GTE_SWC2(13, *(unsigned int *)(cp + 16));
                                    if (area != 0) {
                                        GTE_SWC2_V(14, *(unsigned int *)(cp + 24));
                                        *(unsigned int *)(cp + 4) = rgb;
                                        ctx->sub_tail = cp;
                                        cp = np;
                                    }
                                }
                                prev = ti - 1;
                            } while (ti >= 0);
                            ctx->clip_pkt_out = cp;
                        }
                        i = 3;
                    ft3_sub_pop:
                        {
                            register int prev __asm__("$3");
                            prev = i - 1;
                            while (i >= 0) {
                                register int f0 __asm__("$5");
                                register int f1 __asm__("$3");
                                register int f2 __asm__("$4");
                                register int can_sub __asm__("$7");
                                if (i == 3) {
                                    c0 = &vp[0]; c1p = &vp[1]; c2p = &vp[2];
                                } else {
                                    register unsigned int _o __asm__("$2");
                                    _o = i << 2;
                                    c0 = *(SubVert **)(_o + (unsigned int)stk);
                                    _o = i << 4;
                                    c1p = (SubVert *)((char *)vp + _o);
                                    if (prev < 0) prev = 2;
                                    _o = prev << 4;
                                    c2p = (SubVert *)((char *)vp + _o);
                                }
                                f0 = c0->clip_flags;
                                f1 = c1p->clip_flags;
                                f2 = c2p->clip_flags;
                                i--;
                                if (((f2 & (f0 & f1)) & 0x1f) == 0) {
                                    register int md __asm__("$7");
                                    register int has_clip __asm__("$2");
                                    md = ctx->sub_max_d;
                                    has_clip = f0 | f1;
                                    has_clip = f2 | has_clip;
                                    has_clip &= 0x20;
                                    can_sub = depth < md;
                                    if (has_clip) {
                                        stk[3] = c0;
                                        if (can_sub) {
                                        ft3_sub_push:
                                            stk += 3;
                                            vp += 3;
                                            ((RenderCtx *)((char *)ctx + depth))->sub_idx[0] = i;
                                            depth++;
                                            stk[1] = c1p;
                                            stk[2] = c2p;
                                            goto ft3_sub_top;
                                        }
                                    } else {
                                        register unsigned char *cp __asm__("$5");
                                        register unsigned int clut __asm__("$3");
                                        register unsigned int tpage __asm__("$4");
                                        register int area __asm__("$2");
                                        register int thresh __asm__("$3");
                                        unsigned int rgb0, uvc;
                                        cp = ctx->clip_pkt_out;
                                        GTE_LWC2(12, c1p->sc.sxy);
                                        GTE_LWC2(13, c0->sc.sxy);
                                        GTE_LWC2(14, c2p->sc.sxy);
                                        LWL_OFF(clut, ctx, 165);
                                        tpage = ctx->sub_ct.clut_tp;
                                        GTE_NCLIP();
                                        rgb0 = ctx->clip_rgb;
                                        LWR_OFF(clut, c1p, 2);
                                        *(unsigned int *)(cp + 4) = rgb0;
                                        LWR_OFF(tpage, c0, 2);
                                        *(unsigned int *)(cp + 12) = clut;
                                        LWR_NEW(uvc, c2p, 2);
                                        *(unsigned int *)(cp + 20) = tpage;
                                        *(unsigned int *)(cp + 28) = uvc;
                                        GTE_MFC2(24, area);
                                        thresh = ctx->u184.sub_thresh;
                                        GTE_SWC2(12, *(unsigned int *)(cp + 8));
                                        if (area < 0) area = -area;
                                        {
                                            register int big __asm__("$3");
                                            big = thresh < area;
                                            stk[3] = c0;
                                            if ((big & can_sub) != 0) goto ft3_sub_push;
                                        }
                                        GTE_SWC2_V(13, *(unsigned int *)(cp + 16));
                                        GTE_SWC2_V(14, *(unsigned int *)(cp + 24));
                                        {
                                            register int t7 __asm__("$3");
                                            unsigned int nsh;
                                            t7 = 7;
                                            __asm__ volatile ("" : "=r"(t7) : "0"(t7));
                                            nsh = (unsigned int)(cp + 32) << 8;
                                            cp[3] = t7;
                                            SWL_OFF(nsh, cp, 2);
                                            {
                                                register unsigned char *np2 __asm__("$2");
                                                np2 = cp + 32;
                                                ctx->sub_tail = cp;
                                                ctx->clip_pkt_out = np2;
                                            }
                                        }
                                    }
                                }
                                prev = i - 1;
                            }
                        }
                        depth--;
                        i = ((RenderCtx *)((char *)ctx + depth))->sub_idx[0];
                        stk -= 3;
                        vp -= 3;
                        if (depth >= 0) goto ft3_sub_pop;
                        {
                            unsigned int *sot = ctx->clip_ot;
                            unsigned char *hd = ctx->clip_pkt;
                            unsigned char *cur = ctx->clip_pkt_out;
                            unsigned char *tail = ctx->sub_tail;
                            if (hd != cur) {
                                unsigned int hsh = (unsigned int)hd << 8;
                                unsigned int old;
                                LWL_OFF(old, sot, 2);
                                SWL_OFF(hsh, sot, 2);
                                SWL_OFF(old, tail, 2);
                            }
                        }
                    ft3_sub_reload:
                        pkt = ctx->clip_pkt_out;
                        count = ctx->save_count;
                        w0 = ctx->save_w0;
                    ft3_restore:
                        restore_gte_env(ctx);
                    } else {
                        *(unsigned int *)pkt = 0x07000000;
                        *(unsigned int *)(pkt + 12) = r_uv0;
                        *(unsigned int *)(pkt + 20) = r_uv1;
                        *(unsigned int *)(pkt + 28) = r_uv2;
                        GTE_SWC2_V(14, *(unsigned int *)(pkt + 8));
                        GTE_SWC2_V(13, *(unsigned int *)(pkt + 16));
                        GTE_SWC2_V(12, *(unsigned int *)(pkt + 24));
                        GTE_SWC2_V(6, *(unsigned int *)(pkt + 4));
                        ADD_PRIM(ot, pkt);
                        pkt += 32;
                    }
                }
            ft3_next:
                poly += 28;
            }
            model = ctx->model;
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    /* Loop 6: FT4 with clipped subdivision */
    {
        register int count __asm__("$24");
        register unsigned char *poly __asm__("$15");
        count = model->num_ft4;
        poly = ctx->poly_ptr;
        if (count != 0) {
            register unsigned char *pkt __asm__("$9");
            register unsigned int w0 __asm__("$17");
            register SVECTOR *verts __asm__("$7");
            register SVECTOR *v0 __asm__("$21");
            register SVECTOR *v1 __asm__("$20");
            register SVECTOR *v2 __asm__("$19");
            pkt = ctx->pkt;
            w0 = *(unsigned int *)poly;
            verts = ctx->verts;
            UNPACK_V0(v0, verts, w0);
            UNPACK_V1(v1, verts, w0);
            UNPACK_V2(v2, verts, w0);
            __asm__ ("" : "=r"(count) : "0"(count));
            while (count != 0) {
                register unsigned int cur_w0 __asm__("$18");
                register unsigned int w1 __asm__("$25");
                register unsigned int v3_0 __asm__("$3");
                register unsigned int v3_1 __asm__("$4");
                register unsigned int env_flag __asm__("$10");
                register unsigned int *ot __asm__("$22");
                register unsigned int *ot_e __asm__("$18");
                SVECTOR *v3;
                register int flag __asm__("$14");
                register int rtps_flag __asm__("$2");
                register int flip __asm__("$13");
                register int opz1 __asm__("$12");
                register int opz2 __asm__("$8");
                register int sz1 __asm__("$6");
                register int sz2 __asm__("$5");
                register int sz3 __asm__("$8");
                register int sz4 __asm__("$3");
                register int near_z __asm__("$11");
                register int shift __asm__("$10");
                register int max_z __asm__("$4");
                register int zval __asm__("$11");
                register int cull __asm__("$4");
                register int c1 __asm__("$2");
                register int c2 __asm__("$3");
                unsigned int uv0, uv1, uv2;
                int area_sum;
                GTE_LOAD_V0(v1);
                GTE_LOAD_V1(v2);
                GTE_SWC2_V(0, *(int *)&ctx->u304.clip.v[1].pos.vx);
                GTE_SWC2_V(1, *(int *)&ctx->u304.clip.v[1].pos.vz);
                GTE_LOAD_V2(v0);
                verts = ctx->verts;
                __asm__ volatile ("" : "=r"(verts) : "0"(verts));
                cur_w0 = w0;
                GTE_RTPT();
                w1 = *(unsigned int *)(poly + 4);
                w0 = *(unsigned int *)(poly + 28);
                v3 = &verts[w1 & 0x1ff];
                v3_0 = *(unsigned int *)v3;
                v3_1 = *((unsigned int *)v3 + 1);
                GTE_SWC2_V(12, ctx->saved_quad_sxy);
                GTE_SWC2_V(12, ctx->u304.clip.v[1].sc.sxy);
                GTE_CFC2(31, flag);
                flip = ctx->flip_cull;
                ot = ctx->ot;
                GTE_NCLIP();
                UNPACK_V0(v0, verts, w0);
                UNPACK_V1(v1, verts, w0);
                __asm__ volatile (".set noreorder\n\tmtc2 %0, $0\n\tmtc2 %1, $1\n\t.set reorder" : : "r"(v3_0), "r"(v3_1));
                GTE_MFC2(24, opz1);
                GTE_MFC2(17, sz1);
                GTE_MFC2(18, sz2);
                GTE_MFC2(19, sz3);
                near_z = ctx->near_z;
                shift = ctx->pos_shift;
                GTE_RTPS();
                UNPACK_V2(v2, verts, w0);
                if (flip == 0) opz1 = -opz1;
                max_z = sz1;
                c1 = sz2 < max_z; c2 = max_z < sz2;
                if (c1) sz1 = sz2;
                if (c2) max_z = sz2;
                c1 = sz3 < sz1; c2 = max_z < sz3;
                if (c1) sz1 = sz3;
                count--;
                if (c2) max_z = sz3;
                GTE_CFC2(31, rtps_flag);
                GTE_MFC2(19, sz4);
                flag |= rtps_flag;
                c1 = max_z < sz4;
                GTE_NCLIP();
                {
                    register int c4 __asm__("$5");
                    register int too_near __asm__("$2");
                    register int z_mode __asm__("$3");
                    c4 = sz4 < sz1;
                    if (c1) max_z = sz4;
                    if (c4) sz1 = sz4;
                    too_near = max_z < near_z;
                    z_mode = w1 >> 31;
                    if (too_near) goto ft4_next;
                    zval = sz1 << shift;
                    if (z_mode != 0) zval = max_z << shift;
                }
                GTE_MFC2(24, opz2);
                cull = (int)cur_w0 & opz1;
                if (flip != 0) opz2 = -opz2;
                cull &= opz2;
                if (flag < 0) {
                    cull = 0;
                    if ((int)cur_w0 < 0) {
                        GTE_SWC2_V(2, *(int *)&ctx->u304.clip.v[2].pos.vx);
                        GTE_SWC2_V(3, *(int *)&ctx->u304.clip.v[2].pos.vz);
                        GTE_SWC2_V(4, *(int *)&ctx->u304.clip.v[0].pos.vx);
                        GTE_SWC2_V(5, *(int *)&ctx->u304.clip.v[0].pos.vz);
                        cull = clip_backface_test(ctx) ^ flip;
                    }
                }
                if (cull < 0) goto ft4_next;
                zval >>= 13;
                {
                    register int zok __asm__("$2");
                    register unsigned int ot_off __asm__("$2");
                    env_flag = ctx->env_mask;
                    zok = zval < 4096;
                    env_flag &= cur_w0;
                    if (!zok) zval = 4095;
                    ot_off = zval << 2;
                    ot_e = (unsigned int *)((char *)ot + ot_off);
                }
                GTE_SWC2_V(12, ctx->u304.clip.v[2].sc.sxy);
                if (opz1 < 0) opz1 = -opz1;
                GTE_SWC2_V(13, ctx->u304.clip.v[0].sc.sxy);
                if (opz2 < 0) opz2 = -opz2;
                GTE_SWC2_V(14, ctx->u304.clip.v[3].sc.sxy);
                area_sum = opz1 + opz2;
                CHECK_SCREEN_QUAD_NOSWC(ctx, flag, ft4_next);
                if (env_flag != 0) {
                    ENV_PASS_QUAD(ctx, pkt, ot_e, poly, w1, flag, count, w0, v0, v1, v2, ft4_restore,
                        area_sum = 1568,
                        do {
                            GTE_LWC2(0, *(int *)&ctx->u304.clip.v[3].pos.vx);
                            GTE_LWC2(1, *(int *)&ctx->u304.clip.v[3].pos.vz);
                            GTE_LWC2(2, *(int *)&ctx->u304.clip.v[2].pos.vx);
                            GTE_LWC2(3, *(int *)&ctx->u304.clip.v[2].pos.vz);
                        } while (0), "$12", "$10", "$13");
                }
                {
                    register unsigned int r_uv0 __asm__("$5");
                    register unsigned int r_base __asm__("$2");
                    register unsigned int r_uv1 __asm__("$7");
                    register unsigned int r_uv2 __asm__("$6");
                    GTE_LWC2(6, *(unsigned int *)(poly + 12));
                    r_uv0 = *(unsigned int *)(poly + 16);
                    r_base = ctx->uv_clut_base;
                    r_uv1 = *(unsigned int *)(poly + 20);
                    r_uv2 = *(unsigned int *)(poly + 24);
                    r_uv0 += r_base;
                    __asm__ volatile ("" : "=r"(r_uv0), "=r"(r_uv1), "=r"(r_uv2) : "0"(r_uv0), "1"(r_uv1), "2"(r_uv2));
                    if (area_sum >= 1568) flag = -1;
                    if (flag < 0) {
                        register int depth __asm__("$15");
                        register int i __asm__("$7");
                        register SubVert **stk __asm__("$12");
                        register SubVert *vp __asm__("$11");
                        register SubVert *c0 __asm__("$9");
                        register SubVert *c1p __asm__("$10");
                        register SubVert *c2p __asm__("$14");
                        register SubVert *c3p __asm__("$13");
                        int sv1_0 = *(int *)&ctx->u304.clip.v[1].pos.vx;
                        int sv1_1 = *(int *)&ctx->u304.clip.v[1].pos.vz;
                        ctx->sub_max_d = 5;
                        ctx->poly_ptr = poly;
                        ctx->save_count = count;
                        ctx->save_w0 = w0;
                        ctx->save_v0 = v0;
                        ctx->save_v1 = v1;
                        ctx->save_v2 = v2;
                        ctx->clip_ot = ot_e;
                        ctx->clip_pkt = pkt;
                        ctx->u184.sub_thresh = 2048;
                        *(int *)&ctx->u304.sub_verts[1].pos.vx = sv1_0;
                        *(int *)&ctx->u304.sub_verts[1].pos.vz = sv1_1;
                        GTE_SWC2_V(6, ctx->clip_rgb);
                        ctx->sub_ct.clut_tp = r_uv1;
                        SWL_OFF(r_uv0, ctx, 165);
                        *(unsigned short *)&ctx->u304.sub_verts[0].u = r_uv0;
                        *(unsigned short *)&ctx->u304.sub_verts[1].u = r_uv1;
                        *(unsigned short *)&ctx->u304.sub_verts[2].u = r_uv2;
                        SWL_OFF(r_uv2, ctx, 355);
                        GTE_SWC2_V(0, *(int *)&ctx->u304.sub_verts[3].pos.vx);
                        GTE_SWC2_V(1, *(int *)&ctx->u304.sub_verts[3].pos.vz);
                        GTE_SWC2_V(2, *(int *)&ctx->u304.sub_verts[2].pos.vx);
                        GTE_SWC2_V(3, *(int *)&ctx->u304.sub_verts[2].pos.vz);
                        GTE_SWC2_V(4, *(int *)&ctx->u304.sub_verts[0].pos.vx);
                        GTE_SWC2_V(5, *(int *)&ctx->u304.sub_verts[0].pos.vz);

                        {
                            register int all_and __asm__("$7");
                            register unsigned int mask __asm__("$5");
                            register int zmax __asm__("$8");
                            register int zmin __asm__("$10");
                            register int j __asm__("$6");
                            register int n_near __asm__("$13");
                            register int sw __asm__("$14");
                            register int sh __asm__("$12");
                            GTE_LWC2(0, *(int *)&ctx->u304.sub_verts[0].pos.vx);
                            GTE_LWC2(1, *(int *)&ctx->u304.sub_verts[0].pos.vz);
                            all_and = 0xffff;
                            vp = &ctx->u304.sub_verts[0];
                            GTE_RTPS();
                            mask = 0xf7ffffff;
                            __asm__ volatile ("" : "=r"(mask) : "0"(mask));
                            zmax = 0;
                            zmin = 0;
                            j = 4;
                            n_near = ctx->near_z;
                            sw = ctx->scr_w;
                            sh = ctx->scr_h;
                            {
                                unsigned char *hd = ctx->clip_pkt;
                                unsigned int r0 = ctx->clip_rgb;
                                ctx->sub_stack[1] = &ctx->u304.sub_verts[1];
                                ctx->sub_stack[2] = &ctx->u304.sub_verts[2];
                                ctx->sub_stack[0] = vp;
                                ctx->sub_stack[3] = &ctx->u304.sub_verts[3];
                                ctx->sub_tail = hd;
                                ctx->clip_pkt_out = hd;
                                ctx->sub_rgb1 = r0 & mask;
                            }
                            do {
                                register int gflag __asm__("$9");
                                register int vz __asm__("$5");
                                register int sx __asm__("$2");
                                register int sy __asm__("$4");
                                register int cf __asm__("$3");
                                register int bx __asm__("$2");
                                register int by __asm__("$2");
                                GTE_CFC2(31, gflag);
                                GTE_SWC2_V(14, vp->sc.sxy);
                                GTE_MFC2(11, vz);
                                GTE_LWC2(0, *(int *)&vp[1].pos.vx);
                                GTE_LWC2(1, *(int *)&vp[1].pos.vz);
                                sx = vp->sc.s.sx;
                                sy = vp->sc.s.sy;
                                GTE_RTPS();
                                j--;
                                cf = (vz < n_near);
                                if (sx < 0) cf |= 2;
                                bx = sw < sx;
                                cf |= bx << 2;
                                if (sy < 0) cf |= 8;
                                by = sh < sy;
                                cf |= by << 4;
                                if (gflag < 0) cf |= 0x20;
                                {
                                    register unsigned short cfs __asm__("$2");
                                    cfs = cf;
                                    __asm__ volatile ("" : "=r"(cfs) : "0"(cfs));
                                    vp->clip_flags = cfs;
                                    cf = cfs;
                                }
                                {
                                    register int cz1 __asm__("$2");
                                    register int cz2 __asm__("$2");
                                    cz1 = vz < zmin;
                                    if (cz1) zmin = vz;
                                    cz2 = zmax < vz;
                                    all_and &= cf;
                                    if (cz2) zmax = vz;
                                }
                                vp++;
                            } while (j != 0);
                            {
                                register int md __asm__("$6");
                                md = ctx->sub_max_d;
                                depth = 0;
                                {
                                    register int chk __asm__("$2");
                                    chk = all_and & 0x1f;
                                    if (chk != 0) goto ft4_sub_reload;
                                    chk = zmax - zmin;
                                    chk >>= md + 1;
                                    chk = zmax - chk;
                                    chk = chk < n_near;
                                    if (chk != 0) goto ft4_sub_reload;
                                }
                            }
                        }
                        stk = ctx->sub_stack;

                    ft4_sub_top:
                        {
                            register SubVert *p1 __asm__("$9");
                            register SubVert *p2 __asm__("$10");
                            register SubVert *p0 __asm__("$7");
                            register SubVert *p3 __asm__("$8");
                            register int a __asm__("$6");
                            register int b __asm__("$5");
                            register int c __asm__("$3");
                            register int d __asm__("$4");
                            register int sw __asm__("$14");
                            register int sh __asm__("$13");
                            register int n_near __asm__("$7");
                            register int j __asm__("$9");
                            p1 = stk[1]; p2 = stk[2]; p0 = stk[0]; p3 = stk[3];
                            a = p1->pos.vx; b = p2->pos.vx; c = p0->pos.vx; d = p3->pos.vx;
                            vp[2].pos.vx = (a + b) >> 1; vp[4].pos.vx = (d + c) >> 1;
                            vp[1].pos.vx = (c + a) >> 1; vp[3].pos.vx = (b + d) >> 1;
                            vp[0].pos.vx = (c + a + b + d) >> 2;
                            a = p1->pos.vy; b = p2->pos.vy; c = p0->pos.vy; d = p3->pos.vy;
                            vp[2].pos.vy = (a + b) >> 1; vp[4].pos.vy = (d + c) >> 1;
                            vp[1].pos.vy = (c + a) >> 1; vp[3].pos.vy = (b + d) >> 1;
                            vp[0].pos.vy = (c + a + b + d) >> 2;
                            a = p1->pos.vz; b = p2->pos.vz; c = p0->pos.vz; d = p3->pos.vz;
                            vp[2].pos.vz = (a + b) >> 1; vp[4].pos.vz = (d + c) >> 1;
                            vp[1].pos.vz = (c + a) >> 1; vp[3].pos.vz = (b + d) >> 1;
                            vp[0].pos.vz = (c + a + b + d) >> 2;
                            GTE_LWC2(0, *(int *)&vp[0].pos.vx);
                            GTE_LWC2(1, *(int *)&vp[0].pos.vz);
                            sw = ctx->scr_w;
                            sh = ctx->scr_h;
                            GTE_RTPS();
                            a = p1->u; b = p2->u; c = p0->u; d = p3->u;
                            vp[2].u = (a + b) >> 1; vp[4].u = (d + c) >> 1;
                            vp[1].u = (c + a) >> 1; vp[3].u = (b + d) >> 1;
                            vp[0].u = (c + a + b + d) >> 2;
                            a = p1->v; b = p2->v; c = p0->v; d = p3->v;
                            vp[2].v = (a + b) >> 1; vp[4].v = (d + c) >> 1;
                            vp[1].v = (c + a) >> 1; vp[3].v = (b + d) >> 1;
                            vp[0].v = (c + a + b + d) >> 2;
                            n_near = ctx->near_z;
                            j = 5;
                            do {
                                register int gflag __asm__("$6");
                                register int vz __asm__("$2");
                                register int sx __asm__("$4");
                                register int sy __asm__("$5");
                                register int cf __asm__("$3");
                                register int bx __asm__("$2");
                                register int by __asm__("$2");
                                GTE_CFC2(31, gflag);
                                GTE_SWC2_V(14, vp->sc.sxy);
                                GTE_MFC2(11, vz);
                                GTE_LWC2(0, *(int *)&vp[1].pos.vx);
                                GTE_LWC2(1, *(int *)&vp[1].pos.vz);
                                sx = vp->sc.s.sx;
                                sy = vp->sc.s.sy;
                                GTE_RTPS();
                                j--;
                                cf = (vz < n_near);
                                if (sx < 0) cf |= 2;
                                bx = sw < sx;
                                cf |= bx << 2;
                                if (sy < 0) cf |= 8;
                                by = sh < sy;
                                cf |= by << 4;
                                if (gflag < 0) cf |= 0x20;
                                vp->clip_flags = cf;
                                vp++;
                            } while (j != 0);
                            vp -= 5;
                        }
                        {
                            register unsigned char *cp __asm__("$5");
                            register unsigned int clut __asm__("$13");
                            register unsigned int tpage __asm__("$10");
                            register int ei __asm__("$9");
                            cp = ctx->clip_pkt_out;
                            LWL_OFF(clut, ctx, 165);
                            tpage = ctx->sub_ct.clut_tp;
                            __asm__ volatile ("" : "=r"(tpage) : "0"(tpage));
                            ei = 3;
                            do {
                                register SubVert *vb __asm__("$6");
                                register SubVert *va __asm__("$7");
                                register SubVert *vm __asm__("$8");
                                vb = stk[1];
                                va = stk[0];
                                vm = &vp[1];
                                if (ei == 0) vb = stk[-3];
                                ei--;
                                if (((va->clip_flags | vb->clip_flags | vm->clip_flags) & 0x20) == 0) {
                                    register int ft3_words __asm__("$4");
                                    register unsigned char *np __asm__("$3");
                                    unsigned int uv_m, rgb1;
                                    int area;
                                    GTE_LWC2(12, va->sc.sxy);
                                    GTE_LWC2(13, vb->sc.sxy);
                                    GTE_LWC2(14, vm->sc.sxy);
                                    ft3_words = 7;
                                    np = cp + 32;
                                    __asm__ volatile ("" : "=r"(ft3_words), "=r"(np) : "0"(ft3_words), "1"(np));
                                    GTE_NCLIP();
                                    rgb1 = ctx->sub_rgb1;
                                    LWR_OFF(clut, va, 2);
                                    *(unsigned int *)(cp + 4) = rgb1;
                                    LWR_OFF(tpage, vb, 2);
                                    *(unsigned int *)(cp + 12) = clut;
                                    LWR_NEW(uv_m, vm, 2);
                                    *(unsigned int *)(cp + 20) = tpage;
                                    *(unsigned int *)(cp + 28) = uv_m;
                                    GTE_MFC2(24, area);
                                    GTE_SWC2(12, *(unsigned int *)(cp + 8));
                                    GTE_SWC2(13, *(unsigned int *)(cp + 16));
                                    if (area != 0) {
                                        unsigned int nsh;
                                        GTE_SWC2_V(14, *(unsigned int *)(cp + 24));
                                        nsh = (unsigned int)np << 8;
                                        cp[3] = ft3_words;
                                        SWL_OFF(nsh, cp, 2);
                                        ctx->sub_tail = cp;
                                        cp = np;
                                    }
                                }
                                vp++;
                                stk++;
                            } while (ei >= 0);
                            ctx->clip_pkt_out = cp;
                            stk -= 4;
                            vp -= 4;
                        }
                        i = 3;
                    ft4_sub_pop:
                        {
                            register int prev __asm__("$3");
                            prev = i - 1;
                            while (i >= 0) {
                                register int f0 __asm__("$6");
                                register int f1 __asm__("$5");
                                register int f2 __asm__("$3");
                                register int f3 __asm__("$4");
                                register int can_sub __asm__("$8");
                                {
                                    register int odd __asm__("$2");
                                    register unsigned int _o __asm__("$2");
                                    odd = i & 1;
                                    prev &= 3;
                                    if (odd == 0) {
                                        _o = i << 2;
                                        c0 = *(SubVert **)(_o + (unsigned int)stk);
                                        _o = (i << 4) + 16;
                                        c1p = (SubVert *)((char *)vp + _o);
                                        c2p = &vp[0];
                                        _o = (prev << 4) + 16;
                                        c3p = (SubVert *)((char *)vp + _o);
                                    } else {
                                        _o = (prev << 4) + 16;
                                        c0 = (SubVert *)((char *)vp + _o);
                                        _o = i << 2;
                                        c1p = *(SubVert **)(_o + (unsigned int)stk);
                                        _o = (i << 4) + 16;
                                        c2p = (SubVert *)((char *)vp + _o);
                                        c3p = &vp[0];
                                    }
                                }
                                f0 = c0->clip_flags;
                                f1 = c1p->clip_flags;
                                f2 = c2p->clip_flags;
                                f3 = c3p->clip_flags;
                                i--;
                                if (((f0 & f1 & f2 & f3) & 0x1f) == 0) {
                                    register int md __asm__("$8");
                                    register int has_clip __asm__("$2");
                                    md = ctx->sub_max_d;
                                    has_clip = (f0 | f1 | f2 | f3) & 0x20;
                                    can_sub = depth < md;
                                    if (has_clip) {
                                        stk[4] = c0;
                                        if (can_sub) {
                                        ft4_sub_push:
                                            vp += 5;
                                            stk += 4;
                                            ((RenderCtx *)((char *)ctx + depth))->sub_idx[0] = i;
                                            depth++;
                                            stk[1] = c1p;
                                            stk[2] = c2p;
                                            stk[3] = c3p;
                                            goto ft4_sub_top;
                                        }
                                    } else {
                                        register unsigned char *cp __asm__("$5");
                                        register unsigned int clut __asm__("$2");
                                        register unsigned int tpage __asm__("$3");
                                        register int a1 __asm__("$4");
                                        register unsigned int rgb0 __asm__("$3");
                                        register unsigned int quad_sxy __asm__("$2");
                                        register unsigned char *np __asm__("$6");
                                        register int thresh __asm__("$3");
                                        register int a2 __asm__("$2");
                                        unsigned int uvc, uvd;
                                        GTE_LWC2(12, c1p->sc.sxy);
                                        GTE_LWC2(13, c0->sc.sxy);
                                        GTE_LWC2(14, c2p->sc.sxy);
                                        cp = ctx->clip_pkt_out;
                                        LWL_OFF(clut, ctx, 165);
                                        GTE_NCLIP();
                                        tpage = ctx->sub_ct.clut_tp;
                                        LWR_OFF(clut, c1p, 2);
                                        LWR_OFF(tpage, c0, 2);
                                        *(unsigned int *)(cp + 12) = clut;
                                        LWR_NEW(uvc, c2p, 2);
                                        *(unsigned int *)(cp + 20) = tpage;
                                        LWR_NEW(uvd, c3p, 2);
                                        *(unsigned int *)(cp + 28) = uvc;
                                        GTE_MFC2(24, a1);
                                        GTE_LWC2(12, c3p->sc.sxy);
                                        *(unsigned int *)(cp + 36) = uvd;
                                        rgb0 = ctx->clip_rgb;
                                        quad_sxy = c1p->sc.sxy;
                                        GTE_NCLIP();
                                        *(unsigned int *)(cp + 8) = quad_sxy;
                                        *(unsigned int *)(cp + 4) = rgb0;
                                        __asm__ volatile ("");
                                        {
                                            register int t9 __asm__("$2");
                                            unsigned int nsh;
                                            t9 = 9;
                                            np = cp + 40;
                                            cp[3] = t9;
                                            nsh = (unsigned int)np << 8;
                                            SWL_OFF(nsh, cp, 2);
                                            thresh = ctx->u184.sub_thresh;
                                            GTE_MFC2(24, a2);
                                            GTE_SWC2(12, *(unsigned int *)(cp + 32));
                                            a1 -= a2;
                                            GTE_SWC2(13, *(unsigned int *)(cp + 16));
                                            if (a1 < 0) a1 = -a1;
                                            GTE_SWC2_V(14, *(unsigned int *)(cp + 24));
                                            {
                                                register int big __asm__("$3");
                                                big = thresh < a1;
                                                stk[4] = c0;
                                                if ((big & can_sub) != 0) goto ft4_sub_push;
                                            }
                                            ctx->sub_tail = cp;
                                            ctx->clip_pkt_out = np;
                                        }
                                    }
                                }
                                prev = i - 1;
                            }
                        }
                        depth--;
                        i = ((RenderCtx *)((char *)ctx + depth))->sub_idx[0];
                        stk -= 4;
                        vp -= 5;
                        if (depth >= 0) goto ft4_sub_pop;
                        {
                            unsigned int *sot = ctx->clip_ot;
                            unsigned char *hd = ctx->clip_pkt;
                            unsigned char *cur = ctx->clip_pkt_out;
                            unsigned char *tail = ctx->sub_tail;
                            if (hd != cur) {
                                unsigned int hsh = (unsigned int)hd << 8;
                                unsigned int old;
                                LWL_OFF(old, sot, 2);
                                SWL_OFF(hsh, sot, 2);
                                SWL_OFF(old, tail, 2);
                            }
                        }
                    ft4_sub_reload:
                        pkt = ctx->clip_pkt_out;
                        poly = ctx->poly_ptr;
                        count = ctx->save_count;
                        w0 = ctx->save_w0;
                        v0 = ctx->save_v0;
                        v1 = ctx->save_v1;
                        v2 = ctx->save_v2;
                    ft4_restore:
                        restore_gte_env(ctx);
                    } else {
                        unsigned int quad_sxy;
                        *(unsigned int *)pkt = 0x09000000;
                        *(unsigned int *)(pkt + 12) = r_uv0;
                        *(unsigned int *)(pkt + 20) = r_uv1;
                        *(unsigned int *)(pkt + 36) = r_uv2;
                        SWL_OFF(r_uv2, pkt, 29);
                        quad_sxy = ctx->saved_quad_sxy;
                        GTE_SWC2_V(12, *(unsigned int *)(pkt + 32));
                        GTE_SWC2_V(13, *(unsigned int *)(pkt + 8));
                        GTE_SWC2_V(14, *(unsigned int *)(pkt + 24));
                        *(unsigned int *)(pkt + 16) = quad_sxy;
                        GTE_SWC2_V(6, *(unsigned int *)(pkt + 4));
                        ADD_PRIM(ot_e, pkt);
                        pkt += 40;
                    }
                }
            ft4_next:
                poly += 28;
            }
            model = ctx->model;
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    /* Loop 7: GT3 */
    {
        register int count __asm__("$24");
        register unsigned char *poly __asm__("$17");
        count = model->num_gt3;
        poly = ctx->poly_ptr;
        if (count != 0) {
            register unsigned int w0 __asm__("$13");
            register unsigned char *pkt __asm__("$8");
            register SVECTOR *verts __asm__("$3");
            register SVECTOR *v0 __asm__("$21");
            register SVECTOR *v1 __asm__("$20");
            register SVECTOR *v2 __asm__("$19");
            w0 = *(unsigned int *)poly;
            pkt = ctx->pkt;
            verts = ctx->verts;
            UNPACK_V0(v0, verts, w0);
            UNPACK_V1(v1, verts, w0);
            UNPACK_V2(v2, verts, w0);
            __asm__ ("" : "=r"(count) : "0"(count));
            while (count != 0) {
                register unsigned int cur_w0 __asm__("$15");
                register unsigned int w1 __asm__("$25");
                register unsigned int env_flag __asm__("$10");
                register unsigned int *ot __asm__("$18");
                register int shift __asm__("$10");
                register int flag __asm__("$12");
                register int sz1 __asm__("$2");
                register int sz2 __asm__("$6");
                register int sz3 __asm__("$7");
                register int near_z __asm__("$9");
                register int flip __asm__("$14");
                register int max_z __asm__("$4");
                register int opz __asm__("$11");
                register int zval __asm__("$9");
                register int cull __asm__("$4");
                register int c1 __asm__("$3");
                register int c2 __asm__("$5");
                unsigned int uv0, uv1, uv2;
                GTE_LOAD_V012(v2, v1, v0);
                verts = ctx->verts;
                __asm__ volatile ("" : "=r"(verts) : "0"(verts));
                cur_w0 = w0;
                GTE_RTPT();
                w0 = *(unsigned int *)(poly + 36);
                w1 = *(unsigned int *)(poly + 4);
                UNPACK_V0(v0, verts, w0);
                UNPACK_V1(v1, verts, w0);
                UNPACK_V2(v2, verts, w0);
                ot = ctx->ot;
                shift = ctx->pos_shift;
                GTE_CFC2(31, flag);
                GTE_MFC2(17, sz1);
                GTE_MFC2(18, sz2);
                GTE_MFC2(19, sz3);
                near_z = ctx->near_z;
                flip = ctx->flip_cull;
                GTE_NCLIP();
                max_z = sz1;
                c1 = sz2 < max_z; c2 = max_z < sz2;
                if (c1) sz1 = sz2;
                if (c2) max_z = sz2;
                c1 = sz3 < sz1; c2 = max_z < sz3;
                if (c1) sz1 = sz3;
                count--;
                if (c2) max_z = sz3;
                GTE_MFC2(24, opz);
                if (flip != 0) opz = -opz;
                {
                    register int too_near __asm__("$3");
                    register int z_mode __asm__("$5");
                    too_near = max_z < near_z;
                    z_mode = w1 >> 31;
                    if (too_near) goto gt3_next;
                    zval = sz1 << shift;
                    if (z_mode != 0) zval = max_z << shift;
                }
                cull = opz & (int)cur_w0;
                if (flag < 0) {
                    cull = 0;
                    if ((int)cur_w0 < 0) {
                        SAVE_V012_CLIP(ctx);
                        cull = clip_backface_test(ctx) ^ flip;
                    }
                }
                if (cull < 0) goto gt3_next;
                zval >>= 13;
                {
                    register int zok __asm__("$3");
                    register unsigned int ot_off __asm__("$2");
                    env_flag = ctx->env_mask;
                    zok = zval < 4096;
                    env_flag &= cur_w0;
                    if (!zok) zval = 4095;
                    ot_off = zval << 2;
                    ot = (unsigned int *)((char *)ot + ot_off);
                }
                CHECK_SCREEN_TRI(ctx, flag, gt3_next);
                if (env_flag != 0) {
                    ENV_PASS_TRI(ctx, pkt, ot, poly, w1, flag, count, w0, gt3_restore, (void)0, (void)0);
                }
                GTE_LWC2(6, *(unsigned int *)(poly + 12));
                GTE_LWC2(20, *(unsigned int *)(poly + 28));
                GTE_LWC2(21, *(unsigned int *)(poly + 32));
                uv0 = *(unsigned int *)(poly + 16) + ctx->uv_clut_base;
                uv1 = *(unsigned int *)(poly + 20);
                uv2 = *(unsigned int *)(poly + 24);
                if (flag < 0) {
                    ctx->save_count = count;
                    ctx->save_w0 = w0;
                    ctx->clip_ot = ot;
                    ctx->clip_pkt = pkt;
                    ctx->u184.clip_nverts = 3;
                    SAVE_V012_CLIP(ctx);
                    ctx->sub_ct.clut_tp = uv1;
                    SWL_OFF(uv0, ctx, 165);
                    ctx->u304.clip.v[0].u = ((uv0 << 7) & 0x7f80) | 0x40;
                    ctx->u304.clip.v[0].v = ((uv0 >> 1) & 0x7f80) | 0x40;
                    ctx->u304.clip.v[1].u = ((uv1 << 7) & 0x7f80) | 0x40;
                    ctx->u304.clip.v[1].v = ((uv1 >> 1) & 0x7f80) | 0x40;
                    ctx->u304.clip.v[2].u = ((uv2 << 7) & 0x7f80) | 0x40;
                    ctx->u304.clip.v[2].v = ((uv2 >> 1) & 0x7f80) | 0x40;
                    GTE_SWC2_V(6, ctx->clip_rgb);
                    GTE_SWC2_V(6, ctx->u304.clip.v[0].rgb);
                    GTE_SWC2_V(20, ctx->u304.clip.v[1].rgb);
                    GTE_SWC2_V(21, ctx->u304.clip.v[2].rgb);
                    clip_poly_gt(ctx);
                    pkt = ctx->clip_pkt_out;
                    count = ctx->save_count;
                    w0 = ctx->save_w0;
                gt3_restore:
                    restore_gte_env(ctx);
                } else {
                    *(unsigned int *)pkt = 0x09000000;
                    *(unsigned int *)(pkt + 12) = uv0;
                    *(unsigned int *)(pkt + 24) = uv1;
                    *(unsigned int *)(pkt + 36) = uv2;
                    GTE_SWC2_V(14, *(unsigned int *)(pkt + 8));
                    GTE_SWC2_V(13, *(unsigned int *)(pkt + 20));
                    GTE_SWC2_V(12, *(unsigned int *)(pkt + 32));
                    GTE_SWC2_V(6, *(unsigned int *)(pkt + 4));
                    GTE_SWC2_V(20, *(unsigned int *)(pkt + 16));
                    GTE_SWC2_V(21, *(unsigned int *)(pkt + 28));
                    ADD_PRIM(ot, pkt);
                    pkt += 40;
                }
            gt3_next:
                poly += 36;
            }
            model = ctx->model;
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    /* Loop 8: GT4 */
    {
        register int count __asm__("$24");
        register unsigned char *poly __asm__("$12");
        count = model->num_gt4;
        poly = ctx->poly_ptr;
        if (count != 0) {
            register unsigned char *pkt __asm__("$9");
            register unsigned int w0 __asm__("$17");
            register SVECTOR *verts __asm__("$7");
            register SVECTOR *v0 __asm__("$21");
            register SVECTOR *v1 __asm__("$20");
            register SVECTOR *v2 __asm__("$19");
            pkt = ctx->pkt;
            w0 = *(unsigned int *)poly;
            verts = ctx->verts;
            UNPACK_V0(v0, verts, w0);
            UNPACK_V1(v1, verts, w0);
            UNPACK_V2(v2, verts, w0);
            __asm__ ("" : "=r"(count) : "0"(count));
            while (count != 0) {
                register unsigned int cur_w0 __asm__("$18");
                register unsigned int w1 __asm__("$25");
                register unsigned int v3_0 __asm__("$3");
                register unsigned int v3_1 __asm__("$4");
                register unsigned int env_flag __asm__("$10");
                register unsigned int *ot __asm__("$22");
                register unsigned int *ot_e __asm__("$18");
                SVECTOR *v3;
                register int flag __asm__("$15");
                register int rtps_flag __asm__("$2");
                register int flip __asm__("$14");
                register int opz1 __asm__("$13");
                register int opz2 __asm__("$11");
                register int sz1 __asm__("$6");
                register int sz2 __asm__("$5");
                register int sz3 __asm__("$8");
                register int sz4 __asm__("$3");
                register int near_z __asm__("$11");
                register int shift __asm__("$10");
                register int max_z __asm__("$4");
                register int zval __asm__("$8");
                register int cull __asm__("$4");
                register int c1 __asm__("$2");
                register int c2 __asm__("$3");
                unsigned int uv0, uv1, uv2;
                
                GTE_LOAD_V0(v1);
                GTE_LOAD_V1(v2);
                GTE_SWC2_V(0, *(int *)&ctx->u304.clip.v[1].pos.vx);
                GTE_SWC2_V(1, *(int *)&ctx->u304.clip.v[1].pos.vz);
                GTE_LOAD_V2(v0);
                verts = ctx->verts;
                __asm__ volatile ("" : "=r"(verts) : "0"(verts));
                cur_w0 = w0;
                GTE_RTPT();
                w1 = *(unsigned int *)(poly + 4);
                w0 = *(unsigned int *)(poly + 40);
                v3 = &verts[w1 & 0x1ff];
                v3_0 = *(unsigned int *)v3;
                v3_1 = *((unsigned int *)v3 + 1);
                GTE_SWC2_V(12, ctx->saved_quad_sxy);
                GTE_SWC2_V(12, ctx->u304.clip.v[1].sc.sxy);
                GTE_CFC2(31, flag);
                flip = ctx->flip_cull;
                ot = ctx->ot;
                GTE_NCLIP();
                UNPACK_V0(v0, verts, w0);
                UNPACK_V1(v1, verts, w0);
                __asm__ volatile (".set noreorder\n\tmtc2 %0, $0\n\tmtc2 %1, $1\n\t.set reorder" : : "r"(v3_0), "r"(v3_1));
                GTE_MFC2(24, opz1);
                GTE_MFC2(17, sz1);
                GTE_MFC2(18, sz2);
                GTE_MFC2(19, sz3);
                near_z = ctx->near_z;
                shift = ctx->pos_shift;
                GTE_RTPS();
                UNPACK_V2(v2, verts, w0);
                if (flip == 0) opz1 = -opz1;
                max_z = sz1;
                c1 = sz2 < max_z; c2 = max_z < sz2;
                if (c1) sz1 = sz2;
                if (c2) max_z = sz2;
                c1 = sz3 < sz1; c2 = max_z < sz3;
                if (c1) sz1 = sz3;
                count--;
                if (c2) max_z = sz3;
                GTE_CFC2(31, rtps_flag);
                GTE_MFC2(19, sz4);
                flag |= rtps_flag;
                c1 = max_z < sz4;
                GTE_NCLIP();
                {
                    register int c4 __asm__("$5");
                    register int too_near __asm__("$2");
                    register int z_mode __asm__("$3");
                    c4 = sz4 < sz1;
                    if (c1) max_z = sz4;
                    if (c4) sz1 = sz4;
                    too_near = max_z < near_z;
                    z_mode = w1 >> 31;
                    if (too_near) goto gt4_next;
                    zval = sz1 << shift;
                    if (z_mode != 0) zval = max_z << shift;
                }
                GTE_MFC2(24, opz2);
                cull = (int)cur_w0 & opz1;
                if (flip != 0) opz2 = -opz2;
                cull &= opz2;
                if (flag < 0) {
                    cull = 0;
                    if ((int)cur_w0 < 0) {
                        GTE_SWC2_V(2, *(int *)&ctx->u304.clip.v[2].pos.vx);
                        GTE_SWC2_V(3, *(int *)&ctx->u304.clip.v[2].pos.vz);
                        GTE_SWC2_V(4, *(int *)&ctx->u304.clip.v[0].pos.vx);
                        GTE_SWC2_V(5, *(int *)&ctx->u304.clip.v[0].pos.vz);
                        cull = clip_backface_test(ctx) ^ flip;
                    }
                }
                if (cull < 0) goto gt4_next;
                zval >>= 13;
                {
                    register int zok __asm__("$2");
                    register unsigned int ot_off __asm__("$2");
                    env_flag = ctx->env_mask;
                    zok = zval < 4096;
                    env_flag &= cur_w0;
                    if (!zok) zval = 4095;
                    ot_off = zval << 2;
                    ot_e = (unsigned int *)((char *)ot + ot_off);
                }
                CHECK_SCREEN_QUAD(ctx, flag, gt4_next);
                if (env_flag != 0) {
                    ENV_PASS_QUAD(ctx, pkt, ot_e, poly, w1, flag, count, w0, v0, v1, v2, gt4_restore, (void)0, (void)0, "$13", "$10", "$14");
                }
                GTE_LWC2(6, *(unsigned int *)(poly + 12));
                GTE_LWC2(20, *(unsigned int *)(poly + 28));
                GTE_LWC2(21, *(unsigned int *)(poly + 32));
                GTE_LWC2(22, *(unsigned int *)(poly + 36));
                {
                    register unsigned int r_uv0 __asm__("$5");
                    register unsigned int r_base __asm__("$2");
                    register unsigned int r_uv2 __asm__("$6");
                    register unsigned int r_uv1 __asm__("$7");
                    r_uv0 = *(unsigned int *)(poly + 16);
                    r_base = ctx->uv_clut_base;
                    r_uv2 = *(unsigned int *)(poly + 24);
                    r_uv1 = *(unsigned int *)(poly + 20);
                    r_uv0 += r_base;
                    if (flag < 0) {
                        register unsigned int u2_s __asm__("$3");
                        register unsigned int v2_s __asm__("$4");
                        register unsigned int clip_uv __asm__("$2");
                        ctx->poly_ptr = poly;
                        ctx->save_count = count;
                        ctx->save_w0 = w0;
                        ctx->save_v0 = v0;
                        ctx->save_v1 = v1;
                        ctx->save_v2 = v2;
                        ctx->clip_ot = ot_e;
                        ctx->clip_pkt = pkt;
                        ctx->u184.clip_nverts = 4;
                        ctx->sub_ct.clut_tp = r_uv1;
                        SWL_OFF(r_uv0, ctx, 165);
                        u2_s = r_uv2 << 7;
                        v2_s = r_uv2 >> 1;
                        r_uv2 >>= 16;
                        clip_uv = ((r_uv0 << 7) & 0x7f80) | 0x40;
                        ctx->u304.clip.v[0].u = clip_uv;
                        clip_uv = ((r_uv0 >> 1) & 0x7f80) | 0x40;
                        ctx->u304.clip.v[0].v = clip_uv;
                        clip_uv = ((r_uv1 << 7) & 0x7f80) | 0x40;
                        ctx->u304.clip.v[1].u = clip_uv;
                        clip_uv = ((r_uv1 >> 1) & 0x7f80) | 0x40;
                        u2_s = (u2_s & 0x7f80) | 0x40;
                        v2_s = (v2_s & 0x7f80) | 0x40;
                        ctx->u304.clip.v[1].v = clip_uv;
                        clip_uv = ((r_uv2 << 7) & 0x7f80) | 0x40;
                        ctx->u304.clip.v[3].u = clip_uv;
                        clip_uv = ((r_uv2 >> 1) & 0x7f80) | 0x40;
                        ctx->u304.clip.v[2].u = u2_s;
                        ctx->u304.clip.v[2].v = v2_s;
                        ctx->u304.clip.v[3].v = clip_uv;
                        SAVE_V012_QUAD_CLIP(ctx);
                        GTE_SWC2_V(6, ctx->clip_rgb);
                        GTE_SWC2_V(6, ctx->u304.clip.v[0].rgb);
                        GTE_SWC2_V(20, ctx->u304.clip.v[1].rgb);
                        GTE_SWC2_V(21, ctx->u304.clip.v[2].rgb);
                        GTE_SWC2_V(22, ctx->u304.clip.v[3].rgb);
                        clip_poly_gt(ctx);
                        pkt = ctx->clip_pkt_out;
                        poly = ctx->poly_ptr;
                        count = ctx->save_count;
                        w0 = ctx->save_w0;
                        v0 = ctx->save_v0;
                        v1 = ctx->save_v1;
                        v2 = ctx->save_v2;
                    gt4_restore:
                        restore_gte_env(ctx);
                    } else {
                        unsigned int quad_sxy;
                        *(unsigned int *)pkt = 0x0c000000;
                        *(unsigned int *)(pkt + 12) = r_uv0;
                        *(unsigned int *)(pkt + 24) = r_uv1;
                        *(unsigned int *)(pkt + 48) = r_uv2;
                        SWL_OFF(r_uv2, pkt, 37);
                        quad_sxy = ctx->saved_quad_sxy;
                        GTE_SWC2_V(12, *(unsigned int *)(pkt + 44));
                        GTE_SWC2_V(13, *(unsigned int *)(pkt + 8));
                        GTE_SWC2_V(14, *(unsigned int *)(pkt + 32));
                        *(unsigned int *)(pkt + 20) = quad_sxy;
                        GTE_SWC2_V(6, *(unsigned int *)(pkt + 4));
                        GTE_SWC2_V(20, *(unsigned int *)(pkt + 16));
                        GTE_SWC2_V(21, *(unsigned int *)(pkt + 40));
                        GTE_SWC2_V(22, *(unsigned int *)(pkt + 28));
                        ADD_PRIM(ot_e, pkt);
                        pkt += 52;
                    }
                }
            gt4_next:
                poly += 40;
            }
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }
}
