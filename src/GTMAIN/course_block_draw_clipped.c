#include <sys/types.h>
#include <libgte.h>
#include "gt_render.h"
#include "gt_mesh_render.h"

void setup_course_block_matrix();
void clip_poly_flat(void *);
void clip_poly_g(void *);
void clip_poly_gt(void *);
void *draw_course_billboards();
int draw_course_light_flares();

typedef struct {
    unsigned int *verts;     /* 0 */
    unsigned int *polys;     /* 4 */
    int before_counts_padding[10];           /* 8..47 */
    unsigned short n_f3;     /* 48 */
    unsigned short n_f4;     /* 50 */
    unsigned short n_g3;     /* 52 */
    unsigned short n_g4;     /* 54 */
    unsigned short n_ft3;    /* 56 */
    unsigned short n_ft4;    /* 58 */
    unsigned short n_gt3;    /* 60 */
    unsigned short n_gt4;    /* 62 */
    unsigned short n_extra1; /* 64 */
    unsigned short n_extra2; /* 66 */
} CarMesh;

typedef struct {
    unsigned short area_thresh; /* 0 */
    unsigned short after_thresh_padding;
    unsigned int hi[3];         /* 4, 8, 12 */
    unsigned int lo[3];         /* 16, 20, 24 */
    unsigned int pad1c;         /* 28 */
} TexEntry;

typedef struct {
    SVECTOR pos;    /* 0..7 */
    short sx, sy;   /* 8..11 */
    short u, v;     /* 12..15 */
    unsigned int rgb; /* 16..19 */
    int pad[3];     /* 20..31 */
} ClipVert;

typedef struct {
    short flags;          /* 0 */
    unsigned char u, v;   /* 2, 3 */
    SVECTOR pos;          /* 4..11 */
    short sx, sy;         /* 12..15 */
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
    unsigned int clip_tex;    /* 164 (clut at 164..165, tpage at 166..167) */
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
    int after_subdiv_padding[3];            /* 912..923 */
    int flip_cull;            /* 924 */
    void *obj;                /* 928 */
    CarMesh *mesh;            /* 932 */
    unsigned char *verts;     /* 936 */
    unsigned short *fog_lut;  /* 940 */
    unsigned char *tex_table; /* 944 */
    unsigned int *ot;         /* 948 */
    unsigned int *pkt;        /* 952 */
    unsigned char *poly_ptr;  /* 956 */
    unsigned char *save_v0;   /* 960 */
    unsigned char *save_v1;   /* 964 */
    unsigned char *save_v2;   /* 968 */
    int pad3cc;               /* 972 */
    unsigned int save_hdr;    /* 976 */
    int unused_before_save_count;               /* 980 */
    int save_count;           /* 984 */
} CarRenderCtx;

#define CLIP_BACKFACE_TEST(ctx, va, vb, vc, out) do { \
    register int cx __asm__("$5") = (ctx)->obj_cam.vx; \
    register int cy __asm__("$6") = (ctx)->obj_cam.vy; \
    register int cz __asm__("$7") = (ctx)->obj_cam.vz; \
    register int m1 __asm__("$5"); \
    register int m2 __asm__("$6"); \
    register int m3 __asm__("$7"); \
    register int r0 __asm__("$3"); \
    register int r1 __asm__("$4"); \
    register int r2 __asm__("$2"); \
    register int n1 __asm__("$2"); \
    register int n2 __asm__("$3"); \
    register int n3 __asm__("$4"); \
    __asm__ ("" : "=r"(cx), "=r"(cy), "=r"(cz) : "0"(cx), "1"(cy), "2"(cz)); \
    { \
        register int a0 __asm__("$2") = (va)->vx; \
        register int a1 __asm__("$3") = (va)->vy; \
        register int a2 __asm__("$2"); \
        register int b0 __asm__("$3"); \
        register int b1 __asm__("$4"); \
        register int b2 __asm__("$2"); \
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
        register int c0 __asm__("$3") = (vb)->vx; \
        register int c1 __asm__("$4") = (vb)->vy; \
        register int c2 __asm__("$2"); \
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
        register int lo __asm__("$2") = m1 & 0xffff; \
        register int hi __asm__("$3") = m2 << 16; \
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
    if ((ctx)->flip_cull != 0) { \
        n3 = -n3; \
    } \
    (out) = n3; \
} while (0)

#define BBOX3_CHECK(sx0, sx1, sx2, sy0, sy1, sy2, flg, on_reject) do { \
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
    flg |= (cap - span); \
    minv = sy0; x1 = sy1; x2 = sy2; maxv = minv; \
    c1 = x1 < minv; c2 = minv < x1; \
    if (c1) minv = x1; if (c2) maxv = x1; \
    c1 = x2 < minv; c2 = maxv < x2; \
    if (c1) minv = x2; cap = 511; if (c2) maxv = x2; \
    lim = ctx->scr_h; span = maxv - minv; \
    if (maxv <= 0 || minv >= lim) on_reject; \
    flg |= (cap - span); \
} while (0)

#define BBOX4_CHECK(sx0, sx1, sx2, sx3, sy0, sy1, sy2, sy3, flg, on_reject) do { \
    register int minv __asm__("$2"); \
    register int x1 __asm__("$3"); \
    register int c1 __asm__("$4"); \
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
    if (maxv <= 0 || minv >= lim) on_reject; \
    flg |= (cap - span); \
    minv = sy0; x1 = sy1; maxv = minv; \
    c1 = x1 < minv; c2 = minv < x1; \
    if (c1) minv = x1; x2 = sy2; if (c2) maxv = x1; \
    c1 = x2 < minv; c2 = maxv < x2; \
    if (c1) minv = x2; x1 = sy3; if (c2) maxv = x2; \
    c1 = x1 < minv; c2 = maxv < x1; \
    if (c1) minv = x1; cap = 511; if (c2) maxv = x1; \
    lim = ctx->scr_h; span = maxv - minv; \
    if (maxv <= 0 || minv >= lim) on_reject; \
    flg |= (cap - span); \
} while (0)

void draw_course_block_clipped(CarRenderCtx *ctx_arg, void *obj, int lod)
{
    register CarRenderCtx *ctx __asm__("$16") = ctx_arg;
    CarMesh *mesh;
    __asm__ ("" : "=r"(ctx) : "0"(ctx));
    mesh = (CarMesh *)((char *)obj + 164);
    if (lod != 0) {
        mesh = *(CarMesh **)((char *)obj + 148);
    }
    ctx->obj = obj;
    ctx->verts = (unsigned char *)mesh->verts;
    setup_course_block_matrix(ctx);
    __asm__ ("" : : : "$23");
    { register unsigned char *p0 __asm__("$2") = (unsigned char *)mesh->polys; ctx->poly_ptr = p0; }

    /* 1. POLY_F3 */
    {
        register int count __asm__("$15") = mesh->n_f3;
        register unsigned char *poly __asm__("$12") = ctx->poly_ptr;
        ctx->mesh = mesh;
        if (count != 0) {
            register unsigned int *pkt __asm__("$10") = ctx->pkt;
            register unsigned int hdr __asm__("$11") = *(unsigned int *)poly;
            register unsigned char *verts __asm__("$3") = ctx->verts;
            register unsigned int idx __asm__("$2");
            register unsigned char *v0 __asm__("$24");
            register unsigned char *v1 __asm__("$18");
            register unsigned char *v2 __asm__("$17");
            idx = (hdr & 0x1ff) << 3; v0 = verts + idx;
            idx = (hdr >> 6) & 0xff8; v1 = verts + idx;
            idx = (hdr >> 15) & 0xff8; v2 = verts + idx;
            __asm__ ("" : "=r"(count) : "0"(count));
            if (count != 0) {
                do {
                    register int flg __asm__("$14");
                    register int near_z __asm__("$6"); int sz1, sz2, sz3, opz, cull, cmp;
                    register int ot_bias __asm__("$9");
                    register int shift __asm__("$21");
                    register unsigned int cur_hdr __asm__("$5");
                    register unsigned int w1 __asm__("$20");
                    register unsigned int *ot __asm__("$19");
                    register unsigned int *ot_e __asm__("$9");
                    GTE_LOAD_V012(v1, v0, v2);
                    count--;
                    cur_hdr = hdr;
                    __asm__ volatile ("nop; nop; c2 0x280030");
                    hdr = *(unsigned int *)(poly + 12);
                    w1 = *(unsigned int *)(poly + 4);
                    {
                        idx = (hdr & 0x1ff) << 3;
                        __asm__ volatile ("" : "=r"(w1), "=r"(idx) : "0"(w1), "1"(idx));
                        verts = ctx->verts;
                        near_z = ctx->near_z;
                        __asm__ volatile ("" : "=r"(near_z) : "0"(near_z));
                        shift = ctx->pos_shift;
                        v0 = verts + idx;
                        idx = (hdr >> 6) & 0xff8;
                        v1 = verts + idx;
                        idx = (hdr >> 15) & 0xff8;
                        v2 = verts + idx;
                    }
                    __asm__ volatile ("cfc2 %0, $31" : "=r"(flg));
                    __asm__ volatile ("mfc2 %0, $17" : "=r"(sz1));
                    __asm__ volatile ("mfc2 %0, $18" : "=r"(sz2));
                    __asm__ volatile ("mfc2 %0, $19" : "=r"(sz3));
                    ot = ctx->ot;
                    __asm__ ("" : "=r"(ot) : "0"(ot));
                    cmp = sz1 < sz2;
                    __asm__ volatile ("nop; nop; c2 0x1400006");
                    ot_bias = cur_hdr >> 23;
                    if (cmp) sz1 = sz2;
                    cmp = sz1 < sz3;
                    ot_bias &= 0x30;
                    if (cmp) sz1 = sz3;
                    { register int _lt __asm__("$2") = sz1 < near_z; if (!_lt) {
                        unsigned int nofog = 0x08000000;
                        __asm__ volatile ("mfc2 %0, $24" : "=r"(opz));
                        cull = opz & (int)cur_hdr;
                        if (flg < 0) {
                            cull = 0;
                            if ((int)cur_hdr < 0) {
                                __asm__ volatile (
                                    "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                    "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                    "swc2 $4, %4\n\tswc2 $5, %5"
                                    : "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[1].pos.vx), "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[1].pos.vz),
                                      "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[0].pos.vx), "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[0].pos.vz),
                                      "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[2].pos.vx), "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[2].pos.vz));
                                CLIP_BACKFACE_TEST(ctx, &((ClipVert *)((char *)ctx->subdiv_v + 20))[0].pos, &((ClipVert *)((char *)ctx->subdiv_v + 20))[1].pos, &((ClipVert *)((char *)ctx->subdiv_v + 20))[2].pos, cull);
                            }
                        }
                        if (cull >= 0) {
                            int fog;
                            sz1 >>= shift;
                            nofog &= w1;
                            if (sz1 >= 4096) sz1 = 4095;
                            fog = 0;
                            if (nofog == 0) {
                                fog = ctx->fog_lut[sz1];
                            }
                            ot_bias += sz1;
                            GTE_SWC2_V(12, *(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[1].sx);
                            GTE_SWC2_V(13, *(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[0].sx);
                            GTE_SWC2_V(14, *(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[2].sx);
                            __asm__ volatile (
                                ".set noreorder\n\t"
                                "lwc2 $6, 8(%0)\n\t"
                                "mtc2 %1, $8\n\t"
                                ".set reorder"
                                : : "r"(poly), "r"(fog));
                            { register unsigned int ot_off __asm__("$2") = ot_bias << 2; ot_e = (unsigned int *)((unsigned char *)ot + ot_off); }
                            __asm__ volatile ("nop; nop; c2 0x780010");
                            BBOX3_CHECK(((ClipVert *)((char *)ctx->subdiv_v + 20))[0].sx, ((ClipVert *)((char *)ctx->subdiv_v + 20))[1].sx, ((ClipVert *)((char *)ctx->subdiv_v + 20))[2].sx,
                                        ((ClipVert *)((char *)ctx->subdiv_v + 20))[0].sy, ((ClipVert *)((char *)ctx->subdiv_v + 20))[1].sy, ((ClipVert *)((char *)ctx->subdiv_v + 20))[2].sy,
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
                                    : "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[1].pos.vx), "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[1].pos.vz),
                                      "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[0].pos.vx), "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[0].pos.vz),
                                      "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[2].pos.vx), "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[2].pos.vz));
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
                                GTE_SWC2_V(22, pkt[1]);
                                GTE_SWC2_V(12, pkt[3]);
                                GTE_SWC2_V(13, pkt[2]);
                                GTE_SWC2_V(14, pkt[4]);
                                ADD_PRIM(ot_e, pkt);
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
        register int count __asm__("$25") = mesh->n_f4;
        register unsigned char *poly __asm__("$24") = ctx->poly_ptr;
        ctx->mesh = mesh;
        if (count != 0) {
            register unsigned int *pkt __asm__("$10") = ctx->pkt;
            register unsigned int hdr __asm__("$12") = *(unsigned int *)poly;
            register unsigned char *verts __asm__("$5") = ctx->verts;
            register unsigned int idx __asm__("$2");
            register unsigned char *v0 __asm__("$20");
            register unsigned char *v1 __asm__("$19");
            register unsigned char *v2 __asm__("$18");
            idx = (hdr & 0x1ff) << 3; v0 = verts + idx;
            idx = (hdr >> 6) & 0xff8; v1 = verts + idx;
            idx = (hdr >> 15) & 0xff8; v2 = verts + idx;
            __asm__ ("" : "=r"(count) : "0"(count));
            if (count != 0) {
                do {
                    register int flg __asm__("$11");
                    int rtps_flag, sz2, sz4, opz1, opz2, cull, cmp;
                    register int sz1 __asm__("$8");
                    register int sz3 __asm__("$6");
                    register int shift __asm__("$9");
                    register int ot_bias __asm__("$13");
                    register int near_z __asm__("$14");
                    unsigned int cur_hdr;
                    register unsigned int v3_w0 __asm__("$3");
                    register unsigned int v3_w1 __asm__("$4");
                    register unsigned int w1 __asm__("$17");
                    register unsigned int *ot __asm__("$9");
                    register unsigned int *ot_e __asm__("$8");
                    register unsigned short *fog_lut __asm__("$21");
                    GTE_LWC2_V3_SAVE0(v1, v2, v0, *(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[1].pos.vx, *(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[1].pos.vz);
                    verts = ctx->verts;
                    __asm__ volatile ("" : "=r"(verts) : "0"(verts));
                    cur_hdr = hdr;
                    __asm__ volatile ("nop; nop; c2 0x280030");
                    w1 = *(unsigned int *)(poly + 4);
                    hdr = *(unsigned int *)(poly + 12);
                    {
                        unsigned int *v3 = (unsigned int *)(verts + ((w1 & 0x1ff) << 3));
                        v3_w0 = v3[0];
                        v3_w1 = v3[1];
                    }
                    GTE_SWC2_V(12, *(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[1].sx);
                    GTE_SWC2_V(12, pkt[3]);
                    __asm__ volatile ("cfc2 %0, $31" : "=r"(flg));
                    near_z = ctx->near_z;
                    __asm__ ("" : "=r"(near_z) : "0"(near_z));
                    count--;
                    __asm__ volatile ("nop; nop; c2 0x1400006");
                    idx = (hdr & 0x1ff) << 3; v0 = verts + idx;
                    idx = (hdr >> 6) & 0xff8; v1 = verts + idx;
                    __asm__ volatile (
                        ".set noreorder\n\t"
                        "mtc2 %1, $0\n\t"
                        "mtc2 %2, $1\n\t"
                        "mfc2 %0, $24\n\t"
                        ".set reorder"
                        : "=r"(opz1) : "r"(v3_w0), "r"(v3_w1));
                    __asm__ volatile ("mfc2 %0, $17" : "=r"(sz1));
                    __asm__ volatile ("mfc2 %0, $18" : "=r"(sz2));
                    __asm__ volatile ("mfc2 %0, $19" : "=r"(sz3));
                    shift = ctx->pos_shift;
                    fog_lut = ctx->fog_lut;
                    __asm__ volatile ("nop; nop; c2 0x180001");
                    cmp = sz1 < sz2;
                    ot_bias = cur_hdr >> 23;
                    if (cmp) sz1 = sz2;
                    cmp = sz1 < sz3;
                    ot_bias &= 0x30;
                    if (cmp) sz1 = sz3;
                    idx = (hdr >> 15) & 0xff8; v2 = verts + idx;
                    __asm__ volatile (
                        ".set noreorder\n\t"
                        "lwc2 $6, 8(%2)\n\t"
                        "cfc2 %0, $31\n\t"
                        "mfc2 %1, $19\n\t"
                        ".set reorder"
                        : "=r"(rtps_flag), "=r"(sz4) : "r"(poly));
                    flg |= rtps_flag;
                    cmp = sz1 < sz4;
                    __asm__ volatile ("nop; nop; c2 0x1400006");
                    opz1 = -opz1;
                    if (cmp) sz1 = sz4;
                    { register int _lt __asm__("$2") = sz1 < near_z; if (!_lt) {
                        register unsigned int nofog __asm__("$15") = 0x08000000;
                        sz1 >>= shift;
                        cull = (int)cur_hdr & opz1;
                        ot = ctx->ot;
                        __asm__ volatile ("mfc2 %0, $24" : "=r"(opz2));
                        cull &= opz2;
                        if (flg < 0) {
                            cull = 0;
                            if ((int)cur_hdr < 0) {
                                __asm__ volatile (
                                    "swc2 $2, %0\n\tswc2 $3, %1\n\t"
                                    "swc2 $4, %2\n\tswc2 $5, %3"
                                    : "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[2].pos.vx), "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[2].pos.vz),
                                      "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[0].pos.vx), "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[0].pos.vz));
                                CLIP_BACKFACE_TEST(ctx, &((ClipVert *)((char *)ctx->subdiv_v + 20))[0].pos, &((ClipVert *)((char *)ctx->subdiv_v + 20))[1].pos, &((ClipVert *)((char *)ctx->subdiv_v + 20))[2].pos, cull);
                            }
                        }
                        if (cull >= 0) {
                            int fog;
                            nofog &= w1;
                            if (sz1 >= 4096) sz1 = 4095;
                            fog = 0;
                            if (nofog == 0) {
                                fog = fog_lut[sz1];
                            }
                            ot_bias += sz1;
                            GTE_SWC2_V(12, *(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[2].sx);
                            GTE_SWC2_V(13, *(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[0].sx);
                            GTE_SWC2_V(14, *(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[3].sx);
                            __asm__ volatile ("mtc2 %0, $8" : : "r"(fog));
                            { register unsigned int ot_off __asm__("$2") = ot_bias << 2; ot_e = (unsigned int *)((unsigned char *)ot + ot_off); }
                            __asm__ volatile ("nop; nop; c2 0x780010");
                            BBOX4_CHECK(((ClipVert *)((char *)ctx->subdiv_v + 20))[0].sx, ((ClipVert *)((char *)ctx->subdiv_v + 20))[1].sx, ((ClipVert *)((char *)ctx->subdiv_v + 20))[2].sx, ((ClipVert *)((char *)ctx->subdiv_v + 20))[3].sx,
                                        ((ClipVert *)((char *)ctx->subdiv_v + 20))[0].sy, ((ClipVert *)((char *)ctx->subdiv_v + 20))[1].sy, ((ClipVert *)((char *)ctx->subdiv_v + 20))[2].sy, ((ClipVert *)((char *)ctx->subdiv_v + 20))[3].sy,
                                        flg, goto L_f4_skip);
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
                                    : "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[3].pos.vx), "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[3].pos.vz),
                                      "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[2].pos.vx), "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[2].pos.vz),
                                      "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[0].pos.vx), "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[0].pos.vz));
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
                                GTE_SWC2_V(22, pkt[1]);
                                GTE_SWC2_V(12, pkt[5]);
                                GTE_SWC2_V(13, pkt[2]);
                                GTE_SWC2_V(14, pkt[4]);
                                ADD_PRIM(ot_e, pkt);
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
        register int count __asm__("$15") = mesh->n_g3;
        register unsigned char *poly __asm__("$11") = ctx->poly_ptr;
        ctx->mesh = mesh;
        if (count != 0) {
            register unsigned int *pkt __asm__("$9") = ctx->pkt;
            register unsigned int hdr __asm__("$12") = *(unsigned int *)poly;
            register unsigned char *verts __asm__("$3") = ctx->verts;
            register unsigned int idx __asm__("$2");
            register unsigned char *v0 __asm__("$24");
            register unsigned char *v1 __asm__("$18");
            register unsigned char *v2 __asm__("$17");
            idx = (hdr & 0x1ff) << 3; v0 = verts + idx;
            idx = (hdr >> 6) & 0xff8; v1 = verts + idx;
            idx = (hdr >> 15) & 0xff8; v2 = verts + idx;
            __asm__ ("" : "=r"(count) : "0"(count));
            if (count != 0) {
                do {
                    register int flg __asm__("$14");
                    register int near_z __asm__("$6"); int sz1, sz2, sz3, opz, cull, cmp;
                    register int ot_bias __asm__("$10");
                    register int shift __asm__("$21");
                    register unsigned int cur_hdr __asm__("$5");
                    register unsigned int w1 __asm__("$19");
                    register unsigned int *ot __asm__("$20");
                    register unsigned int *ot_e __asm__("$10");
                    GTE_LOAD_V012(v1, v0, v2);
                    count--;
                    cur_hdr = hdr;
                    __asm__ volatile ("nop; nop; c2 0x280030");
                    hdr = *(unsigned int *)(poly + 20);
                    w1 = *(unsigned int *)(poly + 4);
                    {
                        idx = (hdr & 0x1ff) << 3;
                        __asm__ volatile ("" : "=r"(w1), "=r"(idx) : "0"(w1), "1"(idx));
                        verts = ctx->verts;
                        near_z = ctx->near_z;
                        __asm__ volatile ("" : "=r"(near_z) : "0"(near_z));
                        shift = ctx->pos_shift;
                        v0 = verts + idx;
                        idx = (hdr >> 6) & 0xff8;
                        v1 = verts + idx;
                        idx = (hdr >> 15) & 0xff8;
                        v2 = verts + idx;
                    }
                    __asm__ volatile ("cfc2 %0, $31" : "=r"(flg));
                    __asm__ volatile ("mfc2 %0, $17" : "=r"(sz1));
                    __asm__ volatile ("mfc2 %0, $18" : "=r"(sz2));
                    __asm__ volatile ("mfc2 %0, $19" : "=r"(sz3));
                    ot = ctx->ot;
                    __asm__ ("" : "=r"(ot) : "0"(ot));
                    cmp = sz1 < sz2;
                    __asm__ volatile ("nop; nop; c2 0x1400006");
                    ot_bias = cur_hdr >> 23;
                    if (cmp) sz1 = sz2;
                    cmp = sz1 < sz3;
                    ot_bias &= 0x30;
                    if (cmp) sz1 = sz3;
                    { register int _lt __asm__("$2") = sz1 < near_z; if (!_lt) {
                        unsigned int nofog = 0x08000000;
                        __asm__ volatile ("mfc2 %0, $24" : "=r"(opz));
                        cull = opz & (int)cur_hdr;
                        if (flg < 0) {
                            cull = 0;
                            if ((int)cur_hdr < 0) {
                                __asm__ volatile (
                                    "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                    "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                    "swc2 $4, %4\n\tswc2 $5, %5"
                                    : "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[1].pos.vx), "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[1].pos.vz),
                                      "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[0].pos.vx), "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[0].pos.vz),
                                      "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[2].pos.vx), "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[2].pos.vz));
                                CLIP_BACKFACE_TEST(ctx, &((ClipVert *)((char *)ctx->subdiv_v + 20))[0].pos, &((ClipVert *)((char *)ctx->subdiv_v + 20))[1].pos, &((ClipVert *)((char *)ctx->subdiv_v + 20))[2].pos, cull);
                            }
                        }
                        if (cull >= 0) {
                            register int fog __asm__("$3");
                            register unsigned int c0 __asm__("$2");
                            sz1 >>= shift;
                            nofog &= w1;
                            if (sz1 >= 4096) sz1 = 4095;
                            fog = 0;
                            if (nofog == 0) {
                                fog = ctx->fog_lut[sz1];
                            }
                            ot_bias += sz1;
                            GTE_SWC2_V(12, *(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[1].sx);
                            GTE_SWC2_V(13, *(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[0].sx);
                            GTE_SWC2_V(14, *(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[2].sx);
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
                            { register unsigned int ot_off __asm__("$2") = ot_bias << 2; ot_e = (unsigned int *)((unsigned char *)ot + ot_off); }
                            __asm__ volatile ("nop; nop; c2 0xf8002a");
                            BBOX3_CHECK(((ClipVert *)((char *)ctx->subdiv_v + 20))[0].sx, ((ClipVert *)((char *)ctx->subdiv_v + 20))[1].sx, ((ClipVert *)((char *)ctx->subdiv_v + 20))[2].sx,
                                        ((ClipVert *)((char *)ctx->subdiv_v + 20))[0].sy, ((ClipVert *)((char *)ctx->subdiv_v + 20))[1].sy, ((ClipVert *)((char *)ctx->subdiv_v + 20))[2].sy,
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
                                GTE_SWC2_V(20, ((ClipVert *)((char *)ctx->subdiv_v + 20))[0].rgb);
                                GTE_SWC2_V(21, ((ClipVert *)((char *)ctx->subdiv_v + 20))[1].rgb);
                                GTE_SWC2_V(22, ((ClipVert *)((char *)ctx->subdiv_v + 20))[2].rgb);
                                __asm__ volatile (
                                    "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                    "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                    "swc2 $4, %4\n\tswc2 $5, %5"
                                    : "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[1].pos.vx), "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[1].pos.vz),
                                      "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[0].pos.vx), "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[0].pos.vz),
                                      "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[2].pos.vx), "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[2].pos.vz));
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
                                GTE_SWC2_V(20, pkt[1]);
                                GTE_SWC2_V(21, pkt[3]);
                                GTE_SWC2_V(22, pkt[5]);
                                GTE_SWC2_V(12, pkt[4]);
                                GTE_SWC2_V(13, pkt[2]);
                                GTE_SWC2_V(14, pkt[6]);
                                ADD_PRIM(ot_e, pkt);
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
        register int count __asm__("$18") = mesh->n_g4;
        register unsigned char *poly __asm__("$12") = ctx->poly_ptr;
        ctx->mesh = mesh;
        if (count != 0) {
            register unsigned int *pkt __asm__("$9") = ctx->pkt;
            register unsigned int hdr __asm__("$13") = *(unsigned int *)poly;
            register unsigned char *verts __asm__("$5") = ctx->verts;
            register unsigned int idx __asm__("$2");
            register unsigned char *v0 __asm__("$20");
            register unsigned char *v1 __asm__("$19");
            register unsigned char *v2 __asm__("$25");
            idx = (hdr & 0x1ff) << 3; v0 = verts + idx;
            idx = (hdr >> 6) & 0xff8; v1 = verts + idx;
            idx = (hdr >> 15) & 0xff8; v2 = verts + idx;
            __asm__ ("" : "=r"(count) : "0"(count));
            if (count != 0) {
                do {
                    register int flg __asm__("$11");
                    int rtps_flag, sz2, sz4, opz1, opz2, cull, cmp;
                    register int sz1 __asm__("$8");
                    register int sz3 __asm__("$6");
                    register int shift __asm__("$10");
                    register int ot_bias __asm__("$14");
                    register int near_z __asm__("$15");
                    unsigned int cur_hdr;
                    register unsigned int v3_w0 __asm__("$3");
                    register unsigned int v3_w1 __asm__("$4");
                    register unsigned int w1 __asm__("$24");
                    register unsigned int *ot __asm__("$10");
                    register unsigned int *ot_e __asm__("$8");
                    register unsigned short *fog_lut __asm__("$21");
                    GTE_LWC2_V3_SAVE0(v1, v2, v0, *(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[1].pos.vx, *(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[1].pos.vz);
                    verts = ctx->verts;
                    __asm__ volatile ("" : "=r"(verts) : "0"(verts));
                    cur_hdr = hdr;
                    __asm__ volatile ("nop; nop; c2 0x280030");
                    w1 = *(unsigned int *)(poly + 4);
                    hdr = *(unsigned int *)(poly + 24);
                    {
                        unsigned int *v3 = (unsigned int *)(verts + ((w1 & 0x1ff) << 3));
                        v3_w0 = v3[0];
                        v3_w1 = v3[1];
                    }
                    GTE_SWC2_V(12, *(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[1].sx);
                    GTE_SWC2_V(12, pkt[4]);
                    __asm__ volatile ("cfc2 %0, $31" : "=r"(flg));
                    near_z = ctx->near_z;
                    __asm__ ("" : "=r"(near_z) : "0"(near_z));
                    count--;
                    __asm__ volatile ("nop; nop; c2 0x1400006");
                    idx = (hdr & 0x1ff) << 3; v0 = verts + idx;
                    idx = (hdr >> 6) & 0xff8; v1 = verts + idx;
                    __asm__ volatile (
                        ".set noreorder\n\t"
                        "mtc2 %1, $0\n\t"
                        "mtc2 %2, $1\n\t"
                        "mfc2 %0, $24\n\t"
                        ".set reorder"
                        : "=r"(opz1) : "r"(v3_w0), "r"(v3_w1));
                    __asm__ volatile ("mfc2 %0, $17" : "=r"(sz1));
                    __asm__ volatile ("mfc2 %0, $18" : "=r"(sz2));
                    __asm__ volatile ("mfc2 %0, $19" : "=r"(sz3));
                    shift = ctx->pos_shift;
                    fog_lut = ctx->fog_lut;
                    __asm__ volatile ("nop; nop; c2 0x180001");
                    cmp = sz1 < sz2;
                    ot_bias = cur_hdr >> 23;
                    if (cmp) sz1 = sz2;
                    cmp = sz1 < sz3;
                    ot_bias &= 0x30;
                    if (cmp) sz1 = sz3;
                    idx = (hdr >> 15) & 0xff8; v2 = verts + idx;
                    __asm__ volatile (
                        ".set noreorder\n\t"
                        "lwc2 $6, 8(%2)\n\t"
                        "cfc2 %0, $31\n\t"
                        "mfc2 %1, $19\n\t"
                        ".set reorder"
                        : "=r"(rtps_flag), "=r"(sz4) : "r"(poly));
                    flg |= rtps_flag;
                    cmp = sz1 < sz4;
                    __asm__ volatile ("nop; nop; c2 0x1400006");
                    opz1 = -opz1;
                    if (cmp) sz1 = sz4;
                    { register int _lt __asm__("$2") = sz1 < near_z; if (!_lt) {
                        register unsigned int nofog __asm__("$17") = 0x08000000;
                        sz1 >>= shift;
                        cull = (int)cur_hdr & opz1;
                        ot = ctx->ot;
                        __asm__ volatile ("mfc2 %0, $24" : "=r"(opz2));
                        cull &= opz2;
                        if (flg < 0) {
                            cull = 0;
                            if ((int)cur_hdr < 0) {
                                __asm__ volatile (
                                    "swc2 $2, %0\n\tswc2 $3, %1\n\t"
                                    "swc2 $4, %2\n\tswc2 $5, %3"
                                    : "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[2].pos.vx), "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[2].pos.vz),
                                      "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[0].pos.vx), "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[0].pos.vz));
                                CLIP_BACKFACE_TEST(ctx, &((ClipVert *)((char *)ctx->subdiv_v + 20))[0].pos, &((ClipVert *)((char *)ctx->subdiv_v + 20))[1].pos, &((ClipVert *)((char *)ctx->subdiv_v + 20))[2].pos, cull);
                            }
                        }
                        if (cull >= 0) {
                            int fog;
                            unsigned int c0;
                            register unsigned int c1 __asm__("$3");
                            register unsigned int c2 __asm__("$4");
                            register unsigned int c3 __asm__("$5");
                            nofog &= w1;
                            if (sz1 >= 4096) sz1 = 4095;
                            fog = 0;
                            if (nofog == 0) {
                                fog = fog_lut[sz1];
                            }
                            ot_bias += sz1;
                            GTE_SWC2_V(12, *(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[2].sx);
                            GTE_SWC2_V(13, *(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[0].sx);
                            GTE_SWC2_V(14, *(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[3].sx);
                            __asm__ volatile ("mtc2 %0, $8" : : "r"(fog));
                            { register unsigned int ot_off __asm__("$2") = ot_bias << 2; ot_e = (unsigned int *)((unsigned char *)ot + ot_off); }
                            __asm__ volatile ("nop; nop; c2 0x780010");
                            c1 = *(unsigned int *)(poly + 12);
                            c2 = *(unsigned int *)(poly + 16);
                            c3 = *(unsigned int *)(poly + 20);
                            __asm__ volatile ("mfc2 %0, $22" : "=r"(c0));
                            __asm__ volatile (
                                ".set noreorder\n\t"
                                "mtc2 %0, $20\n\t"
                                "mtc2 %1, $21\n\t"
                                "mtc2 %2, $22\n\t"
                                ".set reorder"
                                : : "r"(c1), "r"(c2), "r"(c3));
                            ctx->clip_rgb = c0;
                            ((ClipVert *)((char *)ctx->subdiv_v + 20))[0].rgb = c0;
                            __asm__ volatile ("nop; nop; c2 0xf8002a");
                            pkt[1] = c0;
                            BBOX4_CHECK(((ClipVert *)((char *)ctx->subdiv_v + 20))[0].sx, ((ClipVert *)((char *)ctx->subdiv_v + 20))[1].sx, ((ClipVert *)((char *)ctx->subdiv_v + 20))[2].sx, ((ClipVert *)((char *)ctx->subdiv_v + 20))[3].sx,
                                        ((ClipVert *)((char *)ctx->subdiv_v + 20))[0].sy, ((ClipVert *)((char *)ctx->subdiv_v + 20))[1].sy, ((ClipVert *)((char *)ctx->subdiv_v + 20))[2].sy, ((ClipVert *)((char *)ctx->subdiv_v + 20))[3].sy,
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
                                GTE_SWC2_V(20, ((ClipVert *)((char *)ctx->subdiv_v + 20))[1].rgb);
                                GTE_SWC2_V(21, ((ClipVert *)((char *)ctx->subdiv_v + 20))[2].rgb);
                                GTE_SWC2_V(22, ((ClipVert *)((char *)ctx->subdiv_v + 20))[3].rgb);
                                __asm__ volatile (
                                    "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                    "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                    "swc2 $4, %4\n\tswc2 $5, %5"
                                    : "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[3].pos.vx), "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[3].pos.vz),
                                      "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[2].pos.vx), "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[2].pos.vz),
                                      "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[0].pos.vx), "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[0].pos.vz));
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
                                GTE_SWC2_V(20, pkt[3]);
                                GTE_SWC2_V(21, pkt[7]);
                                GTE_SWC2_V(22, pkt[5]);
                                GTE_SWC2_V(12, pkt[8]);
                                GTE_SWC2_V(13, pkt[2]);
                                GTE_SWC2_V(14, pkt[6]);
                                ADD_PRIM(ot_e, pkt);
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
        register int count __asm__("$24") = mesh->n_ft3;
        register unsigned char *poly __asm__("$14") = ctx->poly_ptr;
        ctx->mesh = mesh;
        if (count != 0) {
            register unsigned int *pkt __asm__("$9") = ctx->pkt;
            register unsigned int hdr __asm__("$13") = *(unsigned int *)poly;
            register unsigned char *verts __asm__("$3") = ctx->verts;
            register unsigned int idx __asm__("$2");
            register unsigned char *v0 __asm__("$25");
            register unsigned char *v1 __asm__("$19");
            register unsigned char *v2 __asm__("$18");
            idx = (hdr & 0x1ff) << 3; v0 = verts + idx;
            idx = (hdr >> 6) & 0xff8; v1 = verts + idx;
            idx = (hdr >> 15) & 0xff8; v2 = verts + idx;
            __asm__ ("" : "=r"(count) : "0"(count));
            if (count != 0) {
                do {
                    register int flg __asm__("$12");
                    register int near_z __asm__("$6"); int sz1, sz2, sz3, cull, cmp;
                    register int opz __asm__("$15");
                    register int ot_bias __asm__("$11");
                    register int shift __asm__("$21");
                    register unsigned int cur_hdr __asm__("$5");
                    register unsigned int w1 __asm__("$17");
                    register unsigned int *ot __asm__("$20");
                    register unsigned int *ot_e __asm__("$11");
                    GTE_LOAD_V012(v1, v0, v2);
                    count--;
                    cur_hdr = hdr;
                    __asm__ volatile ("nop; nop; c2 0x280030");
                    hdr = *(unsigned int *)(poly + 12);
                    w1 = *(unsigned int *)(poly + 4);
                    {
                        idx = (hdr & 0x1ff) << 3;
                        __asm__ volatile ("" : "=r"(w1), "=r"(idx) : "0"(w1), "1"(idx));
                        verts = ctx->verts;
                        near_z = ctx->near_z;
                        __asm__ volatile ("" : "=r"(near_z) : "0"(near_z));
                        shift = ctx->pos_shift;
                        v0 = verts + idx;
                        idx = (hdr >> 6) & 0xff8;
                        v1 = verts + idx;
                        idx = (hdr >> 15) & 0xff8;
                        v2 = verts + idx;
                    }
                    __asm__ volatile ("cfc2 %0, $31" : "=r"(flg));
                    __asm__ volatile ("mfc2 %0, $17" : "=r"(sz1));
                    __asm__ volatile ("mfc2 %0, $18" : "=r"(sz2));
                    __asm__ volatile ("mfc2 %0, $19" : "=r"(sz3));
                    ot = ctx->ot;
                    __asm__ ("" : "=r"(ot) : "0"(ot));
                    cmp = sz1 < sz2;
                    __asm__ volatile ("nop; nop; c2 0x1400006");
                    ot_bias = cur_hdr >> 23;
                    if (cmp) sz1 = sz2;
                    cmp = sz1 < sz3;
                    ot_bias &= 0x30;
                    if (cmp) sz1 = sz3;
                    { register int _lt __asm__("$2") = sz1 < near_z; if (!_lt) {
                        unsigned int nofog = 0x08000000;
                        __asm__ volatile ("mfc2 %0, $24" : "=r"(opz));
                        cull = opz & (int)cur_hdr;
                        if (flg < 0) {
                            cull = 0;
                            if ((int)cur_hdr < 0) {
                                __asm__ volatile (
                                    "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                    "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                    "swc2 $4, %4\n\tswc2 $5, %5"
                                    : "=m"(*(int *)&ctx->subdiv_v[1].pos.vx), "=m"(*(int *)&ctx->subdiv_v[1].pos.vz),
                                      "=m"(*(int *)&ctx->subdiv_v[0].pos.vx), "=m"(*(int *)&ctx->subdiv_v[0].pos.vz),
                                      "=m"(*(int *)&ctx->subdiv_v[2].pos.vx), "=m"(*(int *)&ctx->subdiv_v[2].pos.vz));
                                CLIP_BACKFACE_TEST(ctx, &ctx->subdiv_v[0].pos, &ctx->subdiv_v[1].pos, &ctx->subdiv_v[2].pos, cull);
                            }
                        }
                        if (cull >= 0) {
                            int fog;
                            TexEntry *te;
                            unsigned int *uvp;
                            register unsigned int uv0 __asm__("$4");
                            register unsigned int uv1 __asm__("$3");
                            register unsigned int uv2 __asm__("$5");
                            register unsigned char *tt __asm__("$3");
                            sz1 >>= shift;
                            nofog &= w1;
                            if (sz1 >= 4096) sz1 = 4095;
                            fog = 0;
                            if (nofog == 0) {
                                fog = ctx->fog_lut[sz1];
                            }
                            tt = ctx->tex_table;
                            { register unsigned int ti __asm__("$2") = ((w1 << 9) >> 18) << 5; te = (TexEntry *)(tt + ti); }
                            {
                                unsigned int ath;
                                if (opz < 0) opz = -opz;
                                __asm__ volatile ("lhu %0, 0(%1)" : "=r"(ath) : "r"(te));
                                ot_bias += sz1;
                                uvp = te->lo;
                                if (ath < (unsigned int)opz) {
                                    uvp = te->hi;
                                }
                            }
                            GTE_SWC2_V(12, *(int *)&ctx->subdiv_v[1].sx);
                            GTE_SWC2_V(13, *(int *)&ctx->subdiv_v[0].sx);
                            GTE_SWC2_V(14, *(int *)&ctx->subdiv_v[2].sx);
                            __asm__ volatile (
                                ".set noreorder\n\t"
                                "lwc2 $6, 8(%0)\n\t"
                                "mtc2 %1, $8\n\t"
                                ".set reorder"
                                : : "r"(poly), "r"(fog));
                            { register unsigned int ot_off __asm__("$2") = ot_bias << 2; ot_e = (unsigned int *)((unsigned char *)ot + ot_off); }
                            __asm__ volatile ("nop; nop; c2 0x780010");
                            {
                                register int minv __asm__("$2");
                                register int x1 __asm__("$3");
                                register int c1 __asm__("$4");
                                register int c2 __asm__("$5");
                                register int x2 __asm__("$6");
                                register int maxv __asm__("$7");
                                int lim, span, cap;
                                minv = ctx->subdiv_v[0].sx; x1 = ctx->subdiv_v[1].sx; x2 = ctx->subdiv_v[2].sx;
                                __asm__ ("" : "=r"(minv), "=r"(x1), "=r"(x2) : "0"(minv), "1"(x1), "2"(x2));
                                maxv = minv;
                                c1 = x1 < minv; c2 = minv < x1;
                                if (c1) minv = x1; if (c2) maxv = x1;
                                c1 = x2 < minv; c2 = maxv < x2;
                                if (c1) minv = x2; cap = 1023; if (c2) maxv = x2;
                                lim = ctx->scr_w; span = maxv - minv;
                                if (maxv <= 0 || minv >= lim) goto L_ft3_skip;
                                flg |= (cap - span);
                                minv = ctx->subdiv_v[0].sy; x1 = ctx->subdiv_v[1].sy; x2 = ctx->subdiv_v[2].sy;
                                maxv = minv;
                                c1 = x1 < minv; c2 = minv < x1;
                                if (c1) minv = x1; if (c2) maxv = x1;
                                c1 = x2 < minv; c2 = maxv < x2;
                                if (c1) minv = x2; cap = 511; if (c2) maxv = x2;
                                lim = ctx->scr_h; span = maxv - minv;
                                if (maxv <= 0 || minv >= lim) goto L_ft3_skip;
                                {
                                    register int _sm __asm__("$2") = opz < 800;
                                    if (!_sm) flg = -1;
                                    {
                                        register int diff __asm__("$2") = cap - span;
                                        __asm__ ("" : "=r"(flg) : "0"(flg));
                                        flg |= diff;
                                    }
                                }
                            }
                            uv0 = uvp[0];
                            uv1 = uvp[1];
                            uv2 = uvp[2];
                            if (flg < 0) {
                                                                {
                                    register CarRenderCtx *sc __asm__("$12");
                                    register int th __asm__("$2");
                                    {
                                        register int md5 __asm__("$2") = 5;
                                        ctx->subdiv_max_depth = md5;
                                    }
                                    __asm__ volatile ("" : : : "memory");
                                    th = 1152;
                                    __asm__ volatile ("" : "=r"(th) : "0"(th) : "memory");
                                    sc = ctx;
                                    __asm__ volatile ("" : "=r"(sc) : "0"(sc));
                                    ctx->poly_ptr = poly;
                                ctx->save_count = count;
                                ctx->save_hdr = hdr;
                                ctx->save_v0 = v0;
                                ctx->save_v1 = v1;
                                ctx->save_v2 = v2;
                                ctx->clip_ot = ot_e;
                                ctx->clip_pkt = pkt;
                                ctx->u184.subdiv_thresh = th;
                                *(unsigned short *)&ctx->subdiv_v[0].u = uv0;
                                *(unsigned short *)&ctx->subdiv_v[1].u = uv1;
                                *(unsigned short *)&ctx->subdiv_v[2].u = uv2;
                                GTE_SWC2_V(22, ctx->clip_rgb);
                                ctx->clip_tex = uv1;
                                __asm__ volatile ("swl %0, 165(%1)" : : "r"(uv0), "r"(ctx) : "memory");
                                __asm__ volatile (
                                    "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                    "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                    "swc2 $4, %4\n\tswc2 $5, %5"
                                    : "=m"(*(int *)&ctx->subdiv_v[1].pos.vx), "=m"(*(int *)&ctx->subdiv_v[1].pos.vz),
                                      "=m"(*(int *)&ctx->subdiv_v[0].pos.vx), "=m"(*(int *)&ctx->subdiv_v[0].pos.vz),
                                      "=m"(*(int *)&ctx->subdiv_v[2].pos.vx), "=m"(*(int *)&ctx->subdiv_v[2].pos.vz));
                                {
    register SubdivVert *vpool __asm__("$9");
    register int depth __asm__("$15");
    register SubdivVert **pstack __asm__("$13");
    register int and_flags __asm__("$7");
    register int max_z __asm__("$8");
    register int min_z __asm__("$10");
    register int near_z0 __asm__("$14");

    __asm__ volatile (
        "lwc2 $0, 308(%0)\n\t"
        "lwc2 $1, 312(%0)"
        : : "r"(sc));
    {
        register int scr_w __asm__("$15");
        register int scr_h __asm__("$13");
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
            register void *p __asm__("$3") = ctx->clip_pkt;
            register unsigned int crgb __asm__("$2");
            __asm__ volatile ("" : "=r"(p) : "0"(p));
            { register SubdivVert *sv __asm__("$2") = vpool + 1; ctx->subdiv_stk[1] = sv; sv = vpool + 2; ctx->subdiv_stk[2] = sv; }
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
            register int flg __asm__("$11");
            register int ir3 __asm__("$5");
            register int sx __asm__("$2");
            register int sy __asm__("$4");
            int f, c, c1, c2;
            unsigned short sf;
            __asm__ volatile ("cfc2 %0, $31" : "=r"(flg));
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
            if (flg < 0) f |= 0x20;
            {
                register int pool_flags __asm__("$2") = f;
                register unsigned int sf_u __asm__("$3");
                vpool->flags = pool_flags;
                sf_u = (unsigned short)pool_flags;
                __asm__ volatile ("" : "=r"(sf_u) : "0"(sf_u));
                {
                    register int c1r __asm__("$2") = ir3 < min_z;
                    if (c1r) min_z = ir3;
                    {
                        register int c2r __asm__("$2") = max_z < ir3;
                        and_flags &= sf_u;
                        if (c2r) max_z = ir3;
                    }
                }
            }
            vpool++;
        } while (n != 0);
    }

    {
        register int max_d __asm__("$6") = sc->subdiv_max_depth;
        depth = 0;
        {
            register int chk __asm__("$2") = and_flags & 0x1f;
            if (chk == 0) {
                chk = max_z - min_z;
                chk >>= (max_d + 1);
                chk = max_z - chk;
                if (chk >= near_z0) {
                pstack = sc->subdiv_stk;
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
                    register int near_z __asm__("$8");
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
                    scr_w = sc->scr_w;
                    scr_h = sc->scr_h;
                    __asm__ volatile ("nop; nop; c2 0x180001");
                    va = a->u; vb = b->u; vc = c->u;
                    m0 = (va + vb) >> 1; m1 = (vb + vc) >> 1; m2 = (vc + va) >> 1;
                    vpool[0].u = m0; vpool[1].u = m1; vpool[2].u = m2;
                    va = a->v; vb = b->v; vc = c->v;
                    m0 = (va + vb) >> 1; m1 = (vb + vc) >> 1; m2 = (vc + va) >> 1;
                    vpool[0].v = m0; vpool[1].v = m1; vpool[2].v = m2;
                    near_z = sc->near_z;
                    n = 3;
                    do {
                        register int flg __asm__("$7");
                        int sz, sx, sy, f, cmp;
                        __asm__ volatile ("cfc2 %0, $31" : "=r"(flg));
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
                        f = sz < near_z;
                        if (sx < 0) f |= 2;
                        cmp = scr_w < sx;
                        f |= cmp << 2;
                        if (sy < 0) f |= 8;
                        cmp = scr_h < sy;
                        f |= cmp << 4;
                        if (flg < 0) f |= 0x20;
                        vpool->flags = f;
                        vpool++;
                    } while (n != 0);
                    vpool -= 3;
                }
                {
                    register unsigned char *pkt __asm__("$5");
                    register int ft3_words __asm__("$24");
                    register unsigned int rgb __asm__("$17");
                    register unsigned int clut_hi __asm__("$14");
                    register unsigned int tpage_hi __asm__("$11");
                    register int i __asm__("$10");
                    register int prev __asm__("$3");
                    pkt = (unsigned char *)sc->clip_pkt_out;
                    __asm__ volatile ("" : "=r"(pkt) : "0"(pkt));
                    ft3_words = 7;
                    rgb = sc->clip_rgb;
                    __asm__ volatile ("lwl %0, 165(%1)" : "=r"(clut_hi) : "r"(sc));
                    tpage_hi = sc->clip_tex;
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
                            register unsigned int off __asm__("$2") = prev << 4;
                            vb = (SubdivVert *)((unsigned char *)vpool + off);
                            __asm__ volatile ("" : "=r"(vb) : "0"(vb));
                            off = prev << 2;
                            vc = *(SubdivVert **)(off + (unsigned int)pstack);
                        }
                        i--;
                        if (((va->flags | vb->flags | vc->flags) & 0x20) == 0) {
                            int sub_opz;
                            unsigned int sub_uv2;
                            __asm__ volatile (
                                "lwc2 $12, 12(%0)\n\t"
                                "lwc2 $13, 12(%1)\n\t"
                                "lwc2 $14, 12(%2)"
                                : : "r"(va), "r"(vb), "r"(vc));
                            pkt[3] = ft3_words;
                            __asm__ volatile ("lwr %0, 2(%1)" : "=r"(sub_uv2) : "r"(vc));
                            __asm__ volatile ("nop; nop; c2 0x1400006");
                            __asm__ volatile ("lwr %0, 2(%2)" : "=r"(clut_hi) : "0"(clut_hi), "r"(va));
                            *(unsigned int *)(pkt + 28) = sub_uv2;
                            __asm__ volatile ("lwr %0, 2(%2)" : "=r"(tpage_hi) : "0"(tpage_hi), "r"(vb));
                            *(unsigned int *)(pkt + 12) = clut_hi;
                            *(unsigned int *)(pkt + 20) = tpage_hi;
                            {
                                unsigned char *nxt_pkt = pkt + 32;
                                unsigned int nxt = (unsigned int)nxt_pkt << 8;
                                __asm__ volatile ("swl %0, 2(%1)" : : "r"(nxt), "r"(pkt) : "memory");
                                __asm__ volatile ("mfc2 %0, $24" : "=r"(sub_opz));
                                GTE_SWC2(12, *(int *)(pkt + 8));
                                GTE_SWC2(13, *(int *)(pkt + 16));
                                if (sub_opz != 0) {
                                    GTE_SWC2(14, *(int *)(pkt + 24));
                                    *(unsigned int *)(pkt + 4) = rgb;
                                    sc->subdiv_last = pkt;
                                    pkt = nxt_pkt;
                                }
                            }
                        }
                        prev = i - 1;
                    } while (i >= 0);
                    sc->clip_pkt_out = pkt;
                }
                {
                    register int child __asm__("$6") = 3;
                    register int prev __asm__("$3");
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
                            {
                                register unsigned int off __asm__("$2") = child << 2;
                                t0 = *(SubdivVert **)(off + (unsigned int)pstack);
                                off = child << 4;
                                t3 = (SubdivVert *)((unsigned char *)vpool + off);
                                if (prev < 0) prev = 2;
                                off = prev << 4;
                                t2 = (SubdivVert *)((unsigned char *)vpool + off);
                            }
                        }
                        f0 = (unsigned short)t0->flags;
                        __asm__ volatile ("" : "=r"(f0) : "0"(f0));
                        f1 = (unsigned short)t3->flags;
                        f2 = (unsigned short)t2->flags;
                        child--;
                        if (((f2 & (f0 & f1)) & 0x1f) == 0) {
                            register int md __asm__("$7") = sc->subdiv_max_depth;
                            register int any_ovf __asm__("$2") = f0 | f1;
                            register int can_sub __asm__("$7") = depth < md;
                            any_ovf = (f2 | any_ovf) & 0x20;
                            __asm__ ("" : "=r"(can_sub) : "0"(can_sub));
                            if (any_ovf != 0) {
                                pstack[3] = t0;
                                if (can_sub) {
                                L_push:
                                    pstack += 3;
                                    vpool += 3;
                                    sc->subdiv_idx[depth++] = child;
                                    pstack[1] = t3;
                                    pstack[2] = t2;
                                    goto L_subdiv;
                                }
                            } else {
                                register unsigned char *pkt __asm__("$5") = (unsigned char *)sc->clip_pkt_out;
                                register unsigned int uv0 __asm__("$3");
                                register unsigned int uv1 __asm__("$4");
                                register unsigned int uv2 __asm__("$2");
                                int sub_opz;
                                __asm__ volatile (
                                    "lwc2 $12, 12(%0)\n\t"
                                    "lwc2 $13, 12(%1)\n\t"
                                    "lwc2 $14, 12(%2)"
                                    : : "r"(t3), "r"(t0), "r"(t2));
                                __asm__ volatile ("lwl %0, 165(%1)" : "=r"(uv0) : "r"(sc));
                                uv1 = sc->clip_tex;
                                __asm__ volatile ("nop; nop; c2 0x1400006");
                                {
                                    register unsigned int crgb __asm__("$2") = sc->clip_rgb;
                                    __asm__ volatile ("lwr %0, 2(%2)" : "=r"(uv0) : "0"(uv0), "r"(t3));
                                    *(unsigned int *)(pkt + 4) = crgb;
                                }
                                __asm__ volatile ("lwr %0, 2(%2)" : "=r"(uv1) : "0"(uv1), "r"(t0));
                                *(unsigned int *)(pkt + 12) = uv0;
                                __asm__ volatile ("lwr %0, 2(%1)" : "=r"(uv2) : "r"(t2));
                                *(unsigned int *)(pkt + 20) = uv1;
                                *(unsigned int *)(pkt + 28) = uv2;
                                {
                                    register int thresh __asm__("$3");
                                    int sub_cmp;
                                    __asm__ volatile ("mfc2 %0, $24" : "=r"(sub_opz));
                                    thresh = sc->u184.subdiv_thresh;
                                    GTE_SWC2(12, *(int *)(pkt + 8));
                                    if (sub_opz < 0) sub_opz = -sub_opz;
                                    sub_cmp = thresh < sub_opz;
                                    __asm__ ("" : "=r"(sub_cmp) : "0"(sub_cmp));
                                    pstack[3] = t0;
                                    if ((sub_cmp & can_sub) != 0) {
                                        goto L_push;
                                    }
                                }
                                GTE_SWC2_V(13, *(int *)(pkt + 16));
                                GTE_SWC2_V(14, *(int *)(pkt + 24));
                                {
                                    register int ft3_words __asm__("$3") = 7;
                                    register unsigned int nxt __asm__("$2") = (unsigned int)(pkt + 32);
                                    __asm__ volatile ("" : "=r"(ft3_words), "=r"(nxt) : "0"(ft3_words), "1"(nxt));
                                    nxt <<= 8;
                                    pkt[3] = ft3_words;
                                    __asm__ volatile ("swl %1, 2(%0)" : "=r"(pkt) : "r"(nxt), "0"(pkt) : "memory");
                                    {
                                        register unsigned char *np __asm__("$2") = pkt + 32;
                                        __asm__ volatile ("" : "=r"(np) : "0"(np));
                                        sc->subdiv_last = pkt;
                                        sc->clip_pkt_out = np;
                                    }
                                }
                            }
                        }
                    }
                L_next_child:
                    prev = child - 1;
                    if (child >= 0) goto L_child_loop;
                    depth--;
                    child = sc->subdiv_idx[depth];
                    pstack -= 3;
                    vpool -= 3;
                    if (depth >= 0) goto L_next_child;
                }
                {
                    void *ot = sc->clip_ot;
                    void *p0 = sc->clip_pkt;
                    void *p_end = sc->clip_pkt_out;
                    void *p_last = sc->subdiv_last;
                    if (p0 != p_end) {
                        unsigned int ot_next;
                        unsigned int _sh = (unsigned int)p0 << 8;
                        __asm__ volatile ("lwl %0, 2(%1)" : "=r"(ot_next) : "r"(ot));
                        __asm__ volatile ("swl %0, 2(%1)" : : "r"(_sh), "r"(ot) : "memory");
                        __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_next), "r"(p_last) : "memory");
                    }
                }
            }
        }
    }
    }

    pkt = (unsigned int *)sc->clip_pkt_out;
}
                                poly = ctx->poly_ptr;
                                count = ctx->save_count;
                                hdr = ctx->save_hdr;
                                v0 = ctx->save_v0;
                                v1 = ctx->save_v1;
                                v2 = ctx->save_v2;
                                }
                            } else {
                                pkt[0] = 0x07000000;
                                pkt[3] = uv0;
                                pkt[5] = uv1;
                                pkt[7] = uv2;
                                GTE_SWC2_V(22, pkt[1]);
                                GTE_SWC2_V(12, pkt[4]);
                                GTE_SWC2_V(13, pkt[2]);
                                GTE_SWC2_V(14, pkt[6]);
                                ADD_PRIM(ot_e, pkt);
                                pkt += 8;
                            }
                        }
                    }
                    }
                L_ft3_skip:
                    poly += 12;
                } while (count != 0);
            }
            mesh = ctx->mesh;
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    /* 6. POLY_FT4 */
    {
        register int count __asm__("$18") = mesh->n_ft4;
        register unsigned char *poly __asm__("$24") = ctx->poly_ptr;
        ctx->mesh = mesh;
        if (count != 0) {
            register unsigned int *pkt __asm__("$9") = ctx->pkt;
            register unsigned int hdr __asm__("$14") = *(unsigned int *)poly;
            register unsigned char *verts __asm__("$5") = ctx->verts;
            register unsigned int idx __asm__("$2");
            register unsigned char *v0 __asm__("$25");
            register unsigned char *v1 __asm__("$20");
            register unsigned char *v2 __asm__("$19");
            idx = (hdr & 0x1ff) << 3; v0 = verts + idx;
            idx = (hdr >> 6) & 0xff8; v1 = verts + idx;
            idx = (hdr >> 15) & 0xff8; v2 = verts + idx;
            __asm__ ("" : "=r"(count) : "0"(count));
            if (count != 0) {
                do {
                    register int flg __asm__("$11");
                    int rtps_flag, sz1, sz2, sz3, sz4, cull, cmp;
                    register int near_z __asm__("$12");
                    register int shift __asm__("$7");
                    register int opz1 __asm__("$10");
                    register int opz2 __asm__("$12");
                    register int ot_bias __asm__("$13");
                    register unsigned int cur_hdr __asm__("$6");
                    register unsigned int v3_w0 __asm__("$3");
                    register unsigned int v3_w1 __asm__("$4");
                    register unsigned int w1 __asm__("$17");
                    register unsigned int *ot __asm__("$22");
                    register unsigned int *ot_e __asm__("$13");
                    register unsigned short *fog_lut __asm__("$21");
                    GTE_LWC2_V3_SAVE0(v1, v2, v0, *(int *)&ctx->subdiv_v[1].pos.vx, *(int *)&ctx->subdiv_v[1].pos.vz);
                    verts = ctx->verts;
                    __asm__ volatile ("" : "=r"(verts) : "0"(verts));
                    cur_hdr = hdr;
                    __asm__ volatile ("nop; nop; c2 0x280030");
                    w1 = *(unsigned int *)(poly + 4);
                    hdr = *(unsigned int *)(poly + 12);
                    {
                        unsigned int *v3 = (unsigned int *)(verts + ((w1 & 0x1ff) << 3));
                        v3_w0 = v3[0];
                        v3_w1 = v3[1];
                    }
                    GTE_SWC2_V(12, *(int *)&ctx->subdiv_v[1].sx);
                    GTE_SWC2_V(12, pkt[4]);
                    __asm__ volatile ("cfc2 %0, $31" : "=r"(flg));
                    near_z = ctx->near_z;
                    __asm__ ("" : "=r"(near_z) : "0"(near_z));
                    count--;
                    __asm__ volatile ("nop; nop; c2 0x1400006");
                    idx = (hdr & 0x1ff) << 3; v0 = verts + idx;
                    idx = (hdr >> 6) & 0xff8; v1 = verts + idx;
                    __asm__ volatile (
                        ".set noreorder\n\t"
                        "mtc2 %1, $0\n\t"
                        "mtc2 %2, $1\n\t"
                        "mfc2 %0, $24\n\t"
                        ".set reorder"
                        : "=r"(opz1) : "r"(v3_w0), "r"(v3_w1));
                    __asm__ volatile ("mfc2 %0, $17" : "=r"(sz1));
                    __asm__ volatile ("mfc2 %0, $18" : "=r"(sz2));
                    __asm__ volatile ("mfc2 %0, $19" : "=r"(sz3));
                    shift = ctx->pos_shift;
                    fog_lut = ctx->fog_lut;
                    __asm__ volatile ("nop; nop; c2 0x180001");
                    cmp = sz1 < sz2;
                    ot_bias = cur_hdr >> 23;
                    if (cmp) sz1 = sz2;
                    cmp = sz1 < sz3;
                    ot_bias &= 0x30;
                    if (cmp) sz1 = sz3;
                    idx = (hdr >> 15) & 0xff8; v2 = verts + idx;
                    __asm__ volatile (
                        ".set noreorder\n\t"
                        "lwc2 $6, 8(%2)\n\t"
                        "cfc2 %0, $31\n\t"
                        "mfc2 %1, $19\n\t"
                        ".set reorder"
                        : "=r"(rtps_flag), "=r"(sz4) : "r"(poly));
                    flg |= rtps_flag;
                    cmp = sz1 < sz4;
                    __asm__ volatile ("nop; nop; c2 0x1400006");
                    opz1 = -opz1;
                    if (cmp) sz1 = sz4;
                    { register int _lt __asm__("$2") = sz1 < near_z; if (!_lt) {
                        unsigned int nofog = 0x08000000;
                        sz1 >>= shift;
                        cull = (int)cur_hdr & opz1;
                        ot = ctx->ot;
                        __asm__ volatile ("mfc2 %0, $24" : "=r"(opz2));
                        cull &= opz2;
                        if (flg < 0) {
                            cull = 0;
                            if ((int)cur_hdr < 0) {
                                __asm__ volatile (
                                    "swc2 $2, %0\n\tswc2 $3, %1\n\t"
                                    "swc2 $4, %2\n\tswc2 $5, %3"
                                    : "=m"(*(int *)&ctx->subdiv_v[2].pos.vx), "=m"(*(int *)&ctx->subdiv_v[2].pos.vz),
                                      "=m"(*(int *)&ctx->subdiv_v[0].pos.vx), "=m"(*(int *)&ctx->subdiv_v[0].pos.vz));
                                CLIP_BACKFACE_TEST(ctx, &ctx->subdiv_v[0].pos, &ctx->subdiv_v[1].pos, &ctx->subdiv_v[2].pos, cull);
                            }
                        }
                        if (cull >= 0) {
                            int fog, area;
                            TexEntry *te;
                            unsigned int *uvp;
                            register unsigned int uv0 __asm__("$4");
                            register unsigned int uv1 __asm__("$5");
                            register unsigned int uv2 __asm__("$3");
                            unsigned char *tt;
                            nofog &= w1;
                            if (sz1 >= 4096) sz1 = 4095;
                            fog = 0;
                            if (nofog == 0) {
                                fog = fog_lut[sz1];
                            }
                            ot_bias += sz1;
                            GTE_SWC2_V(12, *(int *)&ctx->subdiv_v[2].sx);
                            GTE_SWC2_V(13, *(int *)&ctx->subdiv_v[0].sx);
                            GTE_SWC2_V(14, *(int *)&ctx->subdiv_v[3].sx);
                            __asm__ volatile ("mtc2 %0, $8" : : "r"(fog));
                            { register unsigned int ot_off __asm__("$2") = ot_bias << 2; ot_e = (unsigned int *)((unsigned char *)ot + ot_off); }
                            __asm__ volatile ("nop; nop; c2 0x780010");
                            {
                                unsigned int ti;
                                tt = ctx->tex_table;
                                ti = w1 << 9;
                                if (opz1 < 0) opz1 = -opz1;
                                __asm__ ("" : "=r"(ti) : "0"(ti));
                                te = (TexEntry *)(tt + ((ti >> 18) << 5));
                                if (opz2 < 0) opz2 = -opz2;
                            }
                            area = opz1 + opz2;
                            uvp = te->lo;
                            if (te->area_thresh < (unsigned int)area) {
                                uvp = te->hi;
                            }
                            {
                                register int minv __asm__("$2");
                                register int x1 __asm__("$3");
                                register int c1 __asm__("$4");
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
                                lim = ctx->scr_w; span = maxv - minv;
                                if (maxv <= 0 || minv >= lim) goto L_ft4_skip;
                                flg |= (cap - span);
                                minv = ctx->subdiv_v[0].sy; x1 = ctx->subdiv_v[1].sy; maxv = minv;
                                c1 = x1 < minv; c2 = minv < x1;
                                if (c1) minv = x1; x2 = ctx->subdiv_v[2].sy; if (c2) maxv = x1;
                                c1 = x2 < minv; c2 = maxv < x2;
                                if (c1) minv = x2; x1 = ctx->subdiv_v[3].sy; if (c2) maxv = x2;
                                c1 = x1 < minv; c2 = maxv < x1;
                                if (c1) minv = x1; cap = 511; if (c2) maxv = x1;
                                lim = ctx->scr_h; span = maxv - minv;
                                if (maxv <= 0 || minv >= lim) goto L_ft4_skip;
                                {
                                    register int _sm __asm__("$2") = area < 1568;
                                    if (!_sm) flg = -1;
                                    {
                                        register int diff __asm__("$2") = cap - span;
                                        __asm__ ("" : "=r"(flg) : "0"(flg));
                                        flg |= diff;
                                    }
                                }
                            }
                            uv0 = uvp[0];
                            uv1 = uvp[1];
                            uv2 = uvp[2];
                            if (flg < 0) {
                                                                {
                                    register CarRenderCtx *sc __asm__("$15");
                                    register int th __asm__("$2");
                                    {
                                        register int md5 __asm__("$2") = 5;
                                        ctx->subdiv_max_depth = md5;
                                    }
                                    __asm__ volatile ("" : : : "memory");
                                    th = 2048;
                                    __asm__ volatile ("" : "=r"(th) : "0"(th) : "memory");
                                    sc = ctx;
                                    __asm__ volatile ("" : "=r"(sc) : "0"(sc));
                                    ctx->poly_ptr = poly;
                                ctx->save_count = count;
                                ctx->save_hdr = hdr;
                                ctx->save_v0 = v0;
                                ctx->save_v1 = v1;
                                ctx->save_v2 = v2;
                                ctx->clip_ot = ot_e;
                                ctx->clip_pkt = pkt;
                                ctx->u184.subdiv_thresh = th;
                                GTE_SWC2_V(22, ctx->clip_rgb);
                                ctx->clip_tex = uv1;
                                __asm__ volatile ("swl %0, 165(%1)" : : "r"(uv0), "r"(ctx) : "memory");
                                *(unsigned short *)&ctx->subdiv_v[0].u = uv0;
                                *(unsigned short *)&ctx->subdiv_v[1].u = uv1;
                                *(unsigned short *)&ctx->subdiv_v[2].u = uv2;
                                __asm__ volatile ("swl %0, 355(%1)" : : "r"(uv2), "r"(ctx) : "memory");
                                __asm__ volatile (
                                    "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                    "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                    "swc2 $4, %4\n\tswc2 $5, %5"
                                    : "=m"(*(int *)&ctx->subdiv_v[3].pos.vx), "=m"(*(int *)&ctx->subdiv_v[3].pos.vz),
                                      "=m"(*(int *)&ctx->subdiv_v[2].pos.vx), "=m"(*(int *)&ctx->subdiv_v[2].pos.vz),
                                      "=m"(*(int *)&ctx->subdiv_v[0].pos.vx), "=m"(*(int *)&ctx->subdiv_v[0].pos.vz));
                                {
    register SubdivVert *vpool __asm__("$11");
    register int depth __asm__("$17");
    register SubdivVert **pstack __asm__("$12");
    register int and_flags __asm__("$7");
    register int max_z __asm__("$8");
    register int min_z __asm__("$10");
    register int near_z0 __asm__("$13");

    __asm__ volatile (
        "lwc2 $0, 308(%0)\n\t"
        "lwc2 $1, 312(%0)"
        : : "r"(sc));
    {
        register int scr_w __asm__("$14");
        register int scr_h __asm__("$12");
        register int n __asm__("$6");

        and_flags = 0xffff;
        vpool = ctx->subdiv_v;
        __asm__ volatile ("nop; nop; c2 0x180001");
        {
            register unsigned int mask __asm__("$5") = 0xf7ffffff;
            register unsigned int srgb __asm__("$3");
            register void *p __asm__("$4");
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
                register SubdivVert *sv __asm__("$2") = vpool + 1;
                ctx->subdiv_stk[1] = sv;
                sv = vpool + 2;
                ctx->subdiv_stk[2] = sv;
            }
            {
                register SubdivVert *sv3 __asm__("$2") = vpool + 3;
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
            register int flg __asm__("$9");
            register int ir3 __asm__("$5");
            register int sx __asm__("$2");
            register int sy __asm__("$4");
            int f, c, c1, c2;
            unsigned short sf;
            __asm__ volatile ("cfc2 %0, $31" : "=r"(flg));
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
            if (flg < 0) f |= 0x20;
            {
                register int pool_flags __asm__("$2") = f;
                register unsigned int sf_u __asm__("$3");
                vpool->flags = pool_flags;
                sf_u = (unsigned short)pool_flags;
                __asm__ volatile ("" : "=r"(sf_u) : "0"(sf_u));
                {
                    register int c1r __asm__("$2") = ir3 < min_z;
                    if (c1r) min_z = ir3;
                    {
                        register int c2r __asm__("$2") = max_z < ir3;
                        and_flags &= sf_u;
                        if (c2r) max_z = ir3;
                    }
                }
            }
            vpool++;
        } while (n != 0);
    }

    {
        register int max_d __asm__("$6") = sc->subdiv_max_depth;
        depth = 0;
        {
            register int chk __asm__("$2") = and_flags & 0x1f;
            if (chk == 0) {
                chk = max_z - min_z;
                chk >>= (max_d + 1);
                chk = max_z - chk;
                if (chk >= near_z0) {
                pstack = sc->subdiv_stk;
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
                    register int near_z __asm__("$7");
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
                    scr_w = sc->scr_w;
                    scr_h = sc->scr_h;
                    __asm__ volatile ("nop; nop; c2 0x180001");
                    vb = b->u; vc = c->u; va = a->u; vd = d->u;
                    vpool[2].u = (vb + vc) >> 1;
                    vpool[4].u = (vd + va) >> 1;
                    vpool[1].u = (va + vb) >> 1;
                    vpool[3].u = (vc + vd) >> 1;
                    vpool[0].u = (va + vb + vc + vd) >> 2;
                    vb = b->v; vc = c->v; va = a->v; vd = d->v;
                    vpool[2].v = (vb + vc) >> 1;
                    vpool[4].v = (vd + va) >> 1;
                    vpool[1].v = (va + vb) >> 1;
                    vpool[3].v = (vc + vd) >> 1;
                    vpool[0].v = (va + vb + vc + vd) >> 2;
                    near_z = sc->near_z;
                    n = 5;
                    do {
                        register int flg __asm__("$6");
                        int ir3, sx, sy, f, cmp;
                        __asm__ volatile ("cfc2 %0, $31" : "=r"(flg));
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
                        f = ir3 < near_z;
                        if (sx < 0) f |= 2;
                        cmp = scr_w < sx;
                        f |= cmp << 2;
                        if (sy < 0) f |= 8;
                        cmp = scr_h < sy;
                        f |= cmp << 4;
                        if (flg < 0) f |= 0x20;
                        vpool->flags = f;
                        vpool++;
                    } while (n != 0);
                    vpool -= 5;
                }
                {
                    register unsigned char *pkt __asm__("$5") = (unsigned char *)sc->clip_pkt_out;
                    register unsigned int clut_hi __asm__("$13");
                    register unsigned int tpage_hi __asm__("$10");
                    register int i __asm__("$9");
                    __asm__ volatile ("lwl %0, 165(%1)" : "=r"(clut_hi) : "r"(sc));
                    tpage_hi = sc->clip_tex;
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
                            int sub_opz;
                            unsigned int sub_uv2;
                            register int ft3_words __asm__("$4");
                            register unsigned char *nxt_pkt __asm__("$3");
                            register unsigned int srgb __asm__("$2");
                            __asm__ volatile (
                                "lwc2 $12, 12(%0)\n\t"
                                "lwc2 $13, 12(%1)\n\t"
                                "lwc2 $14, 12(%2)"
                                : : "r"(va), "r"(vb), "r"(vc));
                            ft3_words = 7;
                            nxt_pkt = pkt + 32;
                            __asm__ volatile ("" : "=r"(ft3_words), "=r"(nxt_pkt) : "0"(ft3_words), "1"(nxt_pkt));
                            __asm__ volatile ("nop; nop; c2 0x1400006");
                            srgb = sc->subdiv_rgb;
                            __asm__ volatile ("lwr %0, 2(%2)" : "=r"(clut_hi) : "0"(clut_hi), "r"(va));
                            *(unsigned int *)(pkt + 4) = srgb;
                            __asm__ volatile ("lwr %0, 2(%2)" : "=r"(tpage_hi) : "0"(tpage_hi), "r"(vb));
                            *(unsigned int *)(pkt + 12) = clut_hi;
                            __asm__ volatile ("lwr %0, 2(%1)" : "=r"(sub_uv2) : "r"(vc));
                            *(unsigned int *)(pkt + 20) = tpage_hi;
                            *(unsigned int *)(pkt + 28) = sub_uv2;
                            __asm__ volatile ("mfc2 %0, $24" : "=r"(sub_opz));
                            GTE_SWC2(12, *(int *)(pkt + 8));
                            GTE_SWC2(13, *(int *)(pkt + 16));
                            if (sub_opz != 0) {
                                unsigned int nxt;
                                GTE_SWC2(14, *(int *)(pkt + 24));
                                nxt = (unsigned int)nxt_pkt << 8;
                                pkt[3] = ft3_words;
                                __asm__ volatile ("swl %0, 2(%1)" : : "r"(nxt), "r"(pkt) : "memory");
                                sc->subdiv_last = pkt;
                                pkt = nxt_pkt;
                            }
                        }
                        vpool++;
                        pstack++;
                    } while (i >= 0);
                    sc->clip_pkt_out = pkt;
                    pstack -= 4;
                    vpool -= 4;
                }
                {
                    register int child __asm__("$7") = 3;
                    register int prev __asm__("$3");
                    goto L_next_child4;
                L_child_loop4:
                    {
                        register SubdivVert *q0 __asm__("$9");
                        register SubdivVert *q1 __asm__("$10");
                        register SubdivVert *q2 __asm__("$14");
                        register SubdivVert *q3 __asm__("$13");
                        int f0, f1, f2, f3;
                        {
                            register unsigned int off __asm__("$2");
                            prev &= 3;
                            if ((child & 1) == 0) {
                                off = child << 2;
                                q0 = *(SubdivVert **)(off + (unsigned int)pstack);
                                off = (child << 4) + 16;
                                q1 = (SubdivVert *)((unsigned char *)vpool + off);
                                q2 = &vpool[0];
                                off = (prev << 4) + 16;
                                q3 = (SubdivVert *)((unsigned char *)vpool + off);
                            } else {
                                off = (prev << 4) + 16;
                                q0 = (SubdivVert *)((unsigned char *)vpool + off);
                                off = child << 2;
                                q1 = *(SubdivVert **)(off + (unsigned int)pstack);
                                off = (child << 4) + 16;
                                q2 = (SubdivVert *)((unsigned char *)vpool + off);
                                q3 = &vpool[0];
                            }
                        }
                        f0 = (unsigned short)q0->flags;
                        f1 = (unsigned short)q1->flags;
                        f2 = (unsigned short)q2->flags;
                        f3 = (unsigned short)q3->flags;
                        child--;
                        if (((f0 & f1 & f2 & f3) & 0x1f) == 0) {
                            register int md __asm__("$8") = sc->subdiv_max_depth;
                            int any_ovf = (f0 | f1 | f2 | f3) & 0x20;
                            register int can_sub __asm__("$8") = depth < md;
                            __asm__ ("" : "=r"(can_sub) : "0"(can_sub));
                            if (any_ovf != 0) {
                                pstack[4] = q0;
                                if (can_sub) {
                                L_push4:
                                    vpool += 5;
                                    pstack += 4;
                                    sc->subdiv_idx[depth++] = child;
                                    pstack[1] = q1;
                                    pstack[2] = q2;
                                    pstack[3] = q3;
                                    goto L_subdiv4;
                                }
                            } else {
                                register unsigned char *pkt __asm__("$5");
                                unsigned int uv0, uv1, uv2, uv3;
                                register int opz1 __asm__("$4");
                                int child_opz;
                                __asm__ volatile (
                                    "lwc2 $12, 12(%0)\n\t"
                                    "lwc2 $13, 12(%1)\n\t"
                                    "lwc2 $14, 12(%2)"
                                    : : "r"(q1), "r"(q0), "r"(q2));
                                pkt = (unsigned char *)sc->clip_pkt_out;
                                __asm__ volatile ("lwl %0, 165(%1)" : "=r"(uv0) : "r"(sc));
                                __asm__ volatile ("nop; nop; c2 0x1400006");
                                uv1 = sc->clip_tex;
                                __asm__ volatile ("lwr %0, 2(%2)" : "=r"(uv0) : "0"(uv0), "r"(q1));
                                __asm__ volatile ("lwr %0, 2(%2)" : "=r"(uv1) : "0"(uv1), "r"(q0));
                                *(unsigned int *)(pkt + 12) = uv0;
                                __asm__ volatile ("lwr %0, 2(%1)" : "=r"(uv2) : "r"(q2));
                                *(unsigned int *)(pkt + 20) = uv1;
                                __asm__ volatile ("lwr %0, 2(%1)" : "=r"(uv3) : "r"(q3));
                                *(unsigned int *)(pkt + 28) = uv2;
                                {
                                    register unsigned int rgb __asm__("$3");
                                    register unsigned int xy1 __asm__("$2");
                                    register unsigned char *nxt_pkt __asm__("$6");
                                    register int thresh __asm__("$3");
                                    int sub_cmp;
                                    __asm__ volatile ("mfc2 %0, $24" : "=r"(opz1));
                                    __asm__ volatile ("lwc2 $12, 12(%0)" : : "r"(q3));
                                    *(unsigned int *)(pkt + 36) = uv3;
                                    rgb = sc->clip_rgb;
                                    xy1 = *(unsigned int *)&q1->sx;
                                    __asm__ volatile ("nop; nop; c2 0x1400006");
                                    *(unsigned int *)(pkt + 8) = xy1;
                                    *(unsigned int *)(pkt + 4) = rgb;
                                    __asm__ volatile ("" : : : "memory");
                                    {
                                        register int ft4_words __asm__("$2") = 9;
                                        __asm__ volatile ("" : "=r"(ft4_words) : "0"(ft4_words));
                                        nxt_pkt = pkt + 40;
                                        pkt[3] = ft4_words;
                                    }
                                    {
                                        unsigned int nxt = (unsigned int)nxt_pkt << 8;
                                        __asm__ volatile ("swl %0, 2(%1)" : : "r"(nxt), "r"(pkt) : "memory");
                                    }
                                    thresh = sc->u184.subdiv_thresh;
                                    __asm__ volatile ("mfc2 %0, $24" : "=r"(child_opz));
                                    GTE_SWC2(12, *(int *)(pkt + 32));
                                    opz1 -= child_opz;
                                    GTE_SWC2(13, *(int *)(pkt + 16));
                                    if (opz1 < 0) opz1 = -opz1;
                                    GTE_SWC2(14, *(int *)(pkt + 24));
                                    sub_cmp = thresh < opz1;
                                    __asm__ ("" : "=r"(sub_cmp) : "0"(sub_cmp));
                                    pstack[4] = q0;
                                    if ((sub_cmp & can_sub) != 0) {
                                        goto L_push4;
                                    }
                                    sc->subdiv_last = pkt;
                                    sc->clip_pkt_out = nxt_pkt;
                                }
                            }
                        }
                    }
                L_next_child4:
                    prev = child - 1;
                    if (child >= 0) goto L_child_loop4;
                    depth--;
                    child = sc->subdiv_idx[depth];
                    pstack -= 4;
                    vpool -= 5;
                    if (depth >= 0) goto L_next_child4;
                }
                {
                    void *ot = sc->clip_ot;
                    void *p0 = sc->clip_pkt;
                    void *p_end = sc->clip_pkt_out;
                    void *p_last = sc->subdiv_last;
                    if (p0 != p_end) {
                        unsigned int ot_next;
                        unsigned int _sh = (unsigned int)p0 << 8;
                        __asm__ volatile ("lwl %0, 2(%1)" : "=r"(ot_next) : "r"(ot));
                        __asm__ volatile ("swl %0, 2(%1)" : : "r"(_sh), "r"(ot) : "memory");
                        __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_next), "r"(p_last) : "memory");
                    }
                }
            }
        }
    }
    }

    pkt = (unsigned int *)sc->clip_pkt_out;
}
                                poly = ctx->poly_ptr;
                                count = ctx->save_count;
                                hdr = ctx->save_hdr;
                                v0 = ctx->save_v0;
                                v1 = ctx->save_v1;
                                v2 = ctx->save_v2;
                                }
                            } else {
                                pkt[0] = 0x09000000;
                                pkt[3] = uv0;
                                pkt[5] = uv1;
                                pkt[9] = uv2;
                                __asm__ volatile ("swl %0, 29(%1)" : : "r"(uv2), "r"(pkt) : "memory");
                                GTE_SWC2_V(22, pkt[1]);
                                GTE_SWC2_V(12, pkt[8]);
                                GTE_SWC2_V(13, pkt[2]);
                                GTE_SWC2_V(14, pkt[6]);
                                ADD_PRIM(ot_e, pkt);
                                pkt += 10;
                            }
                        }
                    }
                    }
                L_ft4_skip:
                    poly += 12;
                } while (count != 0);
            }
            mesh = ctx->mesh;
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    /* 7. POLY_GT3 */
    {
        register int count __asm__("$24") = mesh->n_gt3;
        register unsigned char *poly __asm__("$12") = ctx->poly_ptr;
        ctx->mesh = mesh;
        if (count != 0) {
            register unsigned int *pkt __asm__("$9") = ctx->pkt;
            register unsigned int hdr __asm__("$13") = *(unsigned int *)poly;
            register unsigned char *verts __asm__("$3") = ctx->verts;
            register unsigned int idx __asm__("$2");
            register unsigned char *v0 __asm__("$25");
            register unsigned char *v1 __asm__("$19");
            register unsigned char *v2 __asm__("$18");
            idx = (hdr & 0x1ff) << 3; v0 = verts + idx;
            idx = (hdr >> 6) & 0xff8; v1 = verts + idx;
            idx = (hdr >> 15) & 0xff8; v2 = verts + idx;
            __asm__ ("" : "=r"(count) : "0"(count));
            if (count != 0) {
                do {
                    register int flg __asm__("$15");
                    register int near_z __asm__("$6"); int sz1, sz2, sz3, cull, cmp;
                    register int opz __asm__("$11");
                    register int ot_bias __asm__("$14");
                    register int shift __asm__("$21");
                    register unsigned int cur_hdr __asm__("$5");
                    register unsigned int w1 __asm__("$17");
                    register unsigned int *ot __asm__("$20");
                    register unsigned int *ot_e __asm__("$11");
                    GTE_LOAD_V012(v1, v0, v2);
                    count--;
                    cur_hdr = hdr;
                    __asm__ volatile ("nop; nop; c2 0x280030");
                    hdr = *(unsigned int *)(poly + 20);
                    w1 = *(unsigned int *)(poly + 4);
                    {
                        idx = (hdr & 0x1ff) << 3;
                        __asm__ volatile ("" : "=r"(w1), "=r"(idx) : "0"(w1), "1"(idx));
                        verts = ctx->verts;
                        near_z = ctx->near_z;
                        __asm__ volatile ("" : "=r"(near_z) : "0"(near_z));
                        shift = ctx->pos_shift;
                        v0 = verts + idx;
                        idx = (hdr >> 6) & 0xff8;
                        v1 = verts + idx;
                        idx = (hdr >> 15) & 0xff8;
                        v2 = verts + idx;
                    }
                    __asm__ volatile ("cfc2 %0, $31" : "=r"(flg));
                    __asm__ volatile ("mfc2 %0, $17" : "=r"(sz1));
                    __asm__ volatile ("mfc2 %0, $18" : "=r"(sz2));
                    __asm__ volatile ("mfc2 %0, $19" : "=r"(sz3));
                    ot = ctx->ot;
                    __asm__ ("" : "=r"(ot) : "0"(ot));
                    cmp = sz1 < sz2;
                    __asm__ volatile ("nop; nop; c2 0x1400006");
                    ot_bias = cur_hdr >> 23;
                    if (cmp) sz1 = sz2;
                    cmp = sz1 < sz3;
                    ot_bias &= 0x30;
                    if (cmp) sz1 = sz3;
                    { register int _lt __asm__("$2") = sz1 < near_z; if (!_lt) {
                        unsigned int nofog = 0x08000000;
                        __asm__ volatile ("mfc2 %0, $24" : "=r"(opz));
                        cull = opz & (int)cur_hdr;
                        if (flg < 0) {
                            cull = 0;
                            if ((int)cur_hdr < 0) {
                                __asm__ volatile (
                                    "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                    "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                    "swc2 $4, %4\n\tswc2 $5, %5"
                                    : "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[1].pos.vx), "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[1].pos.vz),
                                      "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[0].pos.vx), "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[0].pos.vz),
                                      "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[2].pos.vx), "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[2].pos.vz));
                                CLIP_BACKFACE_TEST(ctx, &((ClipVert *)((char *)ctx->subdiv_v + 20))[0].pos, &((ClipVert *)((char *)ctx->subdiv_v + 20))[1].pos, &((ClipVert *)((char *)ctx->subdiv_v + 20))[2].pos, cull);
                            }
                        }
                        if (cull >= 0) {
                            int fog;
                            TexEntry *te;
                            unsigned int *uvp;
                            register unsigned int c0 __asm__("$2");
                            unsigned int uv0, uv1, uv2;
                            register unsigned char *tt __asm__("$3");
                            sz1 >>= shift;
                            nofog &= w1;
                            if (sz1 >= 4096) sz1 = 4095;
                            fog = 0;
                            if (nofog == 0) {
                                fog = ctx->fog_lut[sz1];
                            }
                            tt = ctx->tex_table;
                            { register unsigned int ti __asm__("$2") = ((w1 << 9) >> 18) << 5; te = (TexEntry *)(tt + ti); }
                            {
                                unsigned int ath;
                                if (opz < 0) opz = -opz;
                                __asm__ volatile ("lhu %0, 0(%1)" : "=r"(ath) : "r"(te));
                                ot_bias += sz1;
                                uvp = te->lo;
                                if (ath < (unsigned int)opz) {
                                    uvp = te->hi;
                                }
                            }
                            GTE_SWC2_V(12, *(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[1].sx);
                            GTE_SWC2_V(13, *(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[0].sx);
                            GTE_SWC2_V(14, *(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[2].sx);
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
                            { register unsigned int ot_off __asm__("$2") = ot_bias << 2; ot_e = (unsigned int *)((unsigned char *)ot + ot_off); }
                            __asm__ volatile ("nop; nop; c2 0xf8002a");
                            BBOX3_CHECK(((ClipVert *)((char *)ctx->subdiv_v + 20))[0].sx, ((ClipVert *)((char *)ctx->subdiv_v + 20))[1].sx, ((ClipVert *)((char *)ctx->subdiv_v + 20))[2].sx,
                                        ((ClipVert *)((char *)ctx->subdiv_v + 20))[0].sy, ((ClipVert *)((char *)ctx->subdiv_v + 20))[1].sy, ((ClipVert *)((char *)ctx->subdiv_v + 20))[2].sy,
                                        flg, goto L_gt3_skip);
                            uv0 = uvp[0];
                            uv1 = uvp[1];
                            uv2 = uvp[2];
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
                                ((ClipVert *)((char *)ctx->subdiv_v + 20))[0].u = ((uv0 << 7) & 0x7f80) | 0x40;
                                ((ClipVert *)((char *)ctx->subdiv_v + 20))[0].v = ((uv0 >> 1) & 0x7f80) | 0x40;
                                ((ClipVert *)((char *)ctx->subdiv_v + 20))[1].u = ((uv1 << 7) & 0x7f80) | 0x40;
                                ((ClipVert *)((char *)ctx->subdiv_v + 20))[1].v = ((uv1 >> 1) & 0x7f80) | 0x40;
                                ((ClipVert *)((char *)ctx->subdiv_v + 20))[2].u = ((uv2 << 7) & 0x7f80) | 0x40;
                                ((ClipVert *)((char *)ctx->subdiv_v + 20))[2].v = ((uv2 >> 1) & 0x7f80) | 0x40;
                                GTE_SWC2_V(20, ctx->clip_rgb);
                                GTE_SWC2_V(20, ((ClipVert *)((char *)ctx->subdiv_v + 20))[0].rgb);
                                GTE_SWC2_V(21, ((ClipVert *)((char *)ctx->subdiv_v + 20))[1].rgb);
                                GTE_SWC2_V(22, ((ClipVert *)((char *)ctx->subdiv_v + 20))[2].rgb);
                                __asm__ volatile (
                                    "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                    "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                    "swc2 $4, %4\n\tswc2 $5, %5"
                                    : "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[1].pos.vx), "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[1].pos.vz),
                                      "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[0].pos.vx), "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[0].pos.vz),
                                      "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[2].pos.vx), "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[2].pos.vz));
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
                                pkt[3] = uv0;
                                pkt[6] = uv1;
                                pkt[9] = uv2;
                                GTE_SWC2_V(20, pkt[1]);
                                GTE_SWC2_V(21, pkt[4]);
                                GTE_SWC2_V(22, pkt[7]);
                                GTE_SWC2_V(12, pkt[5]);
                                GTE_SWC2_V(13, pkt[2]);
                                GTE_SWC2_V(14, pkt[8]);
                                ADD_PRIM(ot_e, pkt);
                                pkt += 10;
                            }
                        }
                    }
                    }
                L_gt3_skip:
                    poly += 20;
                } while (count != 0);
            }
            mesh = ctx->mesh;
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    /* 8. POLY_GT4 */
    {
        register int count __asm__("$18") = mesh->n_gt4;
        register unsigned char *poly __asm__("$13") = ctx->poly_ptr;
        ctx->mesh = mesh;
        if (count != 0) {
            register unsigned int *pkt __asm__("$9") = ctx->pkt;
            register unsigned int hdr __asm__("$15") = *(unsigned int *)poly;
            register unsigned char *verts __asm__("$5") = ctx->verts;
            register unsigned int idx __asm__("$2");
            register unsigned char *v0 __asm__("$25");
            register unsigned char *v1 __asm__("$20");
            register unsigned char *v2 __asm__("$19");
            idx = (hdr & 0x1ff) << 3; v0 = verts + idx;
            idx = (hdr >> 6) & 0xff8; v1 = verts + idx;
            idx = (hdr >> 15) & 0xff8; v2 = verts + idx;
            __asm__ ("" : "=r"(count) : "0"(count));
            if (count != 0) {
                do {
                    register int flg __asm__("$12");
                    int rtps_flag, sz1, sz2, sz3, sz4, cull, cmp;
                    register int near_z __asm__("$11");
                    register int shift __asm__("$7");
                    register int opz1 __asm__("$10");
                    register int opz2 __asm__("$11");
                    register int ot_bias __asm__("$14");
                    register unsigned int cur_hdr __asm__("$6");
                    register unsigned int v3_w0 __asm__("$3");
                    register unsigned int v3_w1 __asm__("$4");
                    register unsigned int w1 __asm__("$24");
                    register unsigned int *ot __asm__("$22");
                    register unsigned int *ot_e __asm__("$14");
                    register unsigned short *fog_lut __asm__("$21");
                    GTE_LWC2_V3_SAVE0(v1, v2, v0, *(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[1].pos.vx, *(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[1].pos.vz);
                    verts = ctx->verts;
                    __asm__ volatile ("" : "=r"(verts) : "0"(verts));
                    cur_hdr = hdr;
                    __asm__ volatile ("nop; nop; c2 0x280030");
                    w1 = *(unsigned int *)(poly + 4);
                    hdr = *(unsigned int *)(poly + 24);
                    {
                        unsigned int *v3 = (unsigned int *)(verts + ((w1 & 0x1ff) << 3));
                        v3_w0 = v3[0];
                        v3_w1 = v3[1];
                    }
                    GTE_SWC2_V(12, *(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[1].sx);
                    GTE_SWC2_V(12, pkt[5]);
                    __asm__ volatile ("cfc2 %0, $31" : "=r"(flg));
                    near_z = ctx->near_z;
                    __asm__ ("" : "=r"(near_z) : "0"(near_z));
                    count--;
                    __asm__ volatile ("nop; nop; c2 0x1400006");
                    idx = (hdr & 0x1ff) << 3; v0 = verts + idx;
                    idx = (hdr >> 6) & 0xff8; v1 = verts + idx;
                    __asm__ volatile (
                        ".set noreorder\n\t"
                        "mtc2 %1, $0\n\t"
                        "mtc2 %2, $1\n\t"
                        "mfc2 %0, $24\n\t"
                        ".set reorder"
                        : "=r"(opz1) : "r"(v3_w0), "r"(v3_w1));
                    __asm__ volatile ("mfc2 %0, $17" : "=r"(sz1));
                    __asm__ volatile ("mfc2 %0, $18" : "=r"(sz2));
                    __asm__ volatile ("mfc2 %0, $19" : "=r"(sz3));
                    shift = ctx->pos_shift;
                    fog_lut = ctx->fog_lut;
                    __asm__ volatile ("nop; nop; c2 0x180001");
                    cmp = sz1 < sz2;
                    ot_bias = cur_hdr >> 23;
                    if (cmp) sz1 = sz2;
                    cmp = sz1 < sz3;
                    ot_bias &= 0x30;
                    if (cmp) sz1 = sz3;
                    idx = (hdr >> 15) & 0xff8; v2 = verts + idx;
                    __asm__ volatile (
                        ".set noreorder\n\t"
                        "lwc2 $6, 8(%2)\n\t"
                        "cfc2 %0, $31\n\t"
                        "mfc2 %1, $19\n\t"
                        ".set reorder"
                        : "=r"(rtps_flag), "=r"(sz4) : "r"(poly));
                    flg |= rtps_flag;
                    cmp = sz1 < sz4;
                    __asm__ volatile ("nop; nop; c2 0x1400006");
                    opz1 = -opz1;
                    if (cmp) sz1 = sz4;
                    { register int _lt __asm__("$2") = sz1 < near_z; if (!_lt) {
                        unsigned int nofog = 0x08000000;
                        sz1 >>= shift;
                        cull = (int)cur_hdr & opz1;
                        ot = ctx->ot;
                        __asm__ volatile ("mfc2 %0, $24" : "=r"(opz2));
                        cull &= opz2;
                        if (flg < 0) {
                            cull = 0;
                            if ((int)cur_hdr < 0) {
                                __asm__ volatile (
                                    "swc2 $2, %0\n\tswc2 $3, %1\n\t"
                                    "swc2 $4, %2\n\tswc2 $5, %3"
                                    : "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[2].pos.vx), "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[2].pos.vz),
                                      "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[0].pos.vx), "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[0].pos.vz));
                                CLIP_BACKFACE_TEST(ctx, &((ClipVert *)((char *)ctx->subdiv_v + 20))[0].pos, &((ClipVert *)((char *)ctx->subdiv_v + 20))[1].pos, &((ClipVert *)((char *)ctx->subdiv_v + 20))[2].pos, cull);
                            }
                        }
                        if (cull >= 0) {
                            int fog;
                            register int area __asm__("$3");
                            register TexEntry *te __asm__("$4");
                            unsigned int *uvp;
                            unsigned int c0;
                            register unsigned int uv2 __asm__("$5");
                            register unsigned int uv0 __asm__("$6");
                            register unsigned int uv1 __asm__("$7");
                            register unsigned int c1 __asm__("$3");
                            register unsigned int c2 __asm__("$4");
                            register unsigned int c3 __asm__("$5");
                            register unsigned char *tt __asm__("$3");
                            nofog &= w1;
                            if (sz1 >= 4096) sz1 = 4095;
                            fog = 0;
                            if (nofog == 0) {
                                fog = fog_lut[sz1];
                            }
                            ot_bias += sz1;
                            GTE_SWC2_V(12, *(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[2].sx);
                            GTE_SWC2_V(13, *(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[0].sx);
                            GTE_SWC2_V(14, *(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[3].sx);
                            __asm__ volatile ("mtc2 %0, $8" : : "r"(fog));
                            { register unsigned int ot_off __asm__("$2") = ot_bias << 2; ot_e = (unsigned int *)((unsigned char *)ot + ot_off); }
                            __asm__ volatile ("nop; nop; c2 0x780010");
                            {
                                register unsigned int ti __asm__("$2");
                                tt = ctx->tex_table;
                                ti = w1 << 9;
                                if (opz1 < 0) opz1 = -opz1;
                                __asm__ ("" : "=r"(ti) : "0"(ti));
                                te = (TexEntry *)(tt + ((ti >> 18) << 5));
                                if (opz2 < 0) opz2 = -opz2;
                            }
                            {
                                register unsigned int ath __asm__("$2");
                                __asm__ volatile ("lhu %0, 0(%1)" : "=r"(ath) : "r"(te));
                                area = opz1 + opz2;
                                uvp = te->lo;
                                if (ath < (unsigned int)area) {
                                    uvp = te->hi;
                                }
                            }
                            c1 = *(unsigned int *)(poly + 12);
                            c2 = *(unsigned int *)(poly + 16);
                            c3 = *(unsigned int *)(poly + 20);
                            __asm__ volatile ("mfc2 %0, $22" : "=r"(c0));
                            __asm__ volatile (
                                ".set noreorder\n\t"
                                "mtc2 %0, $20\n\t"
                                "mtc2 %1, $21\n\t"
                                "mtc2 %2, $22\n\t"
                                ".set reorder"
                                : : "r"(c1), "r"(c2), "r"(c3));
                            ctx->clip_rgb = c0;
                            ((ClipVert *)((char *)ctx->subdiv_v + 20))[0].rgb = c0;
                            __asm__ volatile ("nop; nop; c2 0xf8002a");
                            pkt[1] = c0;
                            BBOX4_CHECK(((ClipVert *)((char *)ctx->subdiv_v + 20))[0].sx, ((ClipVert *)((char *)ctx->subdiv_v + 20))[1].sx, ((ClipVert *)((char *)ctx->subdiv_v + 20))[2].sx, ((ClipVert *)((char *)ctx->subdiv_v + 20))[3].sx,
                                        ((ClipVert *)((char *)ctx->subdiv_v + 20))[0].sy, ((ClipVert *)((char *)ctx->subdiv_v + 20))[1].sy, ((ClipVert *)((char *)ctx->subdiv_v + 20))[2].sy, ((ClipVert *)((char *)ctx->subdiv_v + 20))[3].sy,
                                        flg, goto L_gt4_skip);
                            uv2 = uvp[2];
                            uv0 = uvp[0];
                            uv1 = uvp[1];
                            if (flg < 0) {
                                register unsigned int u2 __asm__("$3");
                                register unsigned int v2_uv __asm__("$4");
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
                                { register unsigned int _t __asm__("$2") = ((uv0 << 7) & 0x7f80) | 0x40; __asm__ volatile ("" : "=r"(_t) : "0"(_t)); ((ClipVert *)((char *)ctx->subdiv_v + 20))[0].u = _t; }
                                { register unsigned int _t __asm__("$2") = ((uv0 >> 1) & 0x7f80) | 0x40; ((ClipVert *)((char *)ctx->subdiv_v + 20))[0].v = _t; }
                                ((ClipVert *)((char *)ctx->subdiv_v + 20))[1].u = ((uv1 << 7) & 0x7f80) | 0x40;
                                {
                                    register unsigned int v1v __asm__("$2");
                                    __asm__ volatile ("" : "=r"(u2), "=r"(v2_uv) : "0"(u2), "1"(v2_uv));
                                    v1v = ((uv1 >> 1) & 0x7f80) | 0x40;
                                    u2 = (u2 & 0x7f80) | 0x40;
                                    v2_uv = (v2_uv & 0x7f80) | 0x40;
                                    ((ClipVert *)((char *)ctx->subdiv_v + 20))[1].v = v1v;
                                }
                                { register unsigned int _t __asm__("$2") = ((uv2 << 7) & 0x7f80) | 0x40; __asm__ volatile ("" : "=r"(_t) : "0"(_t)); ((ClipVert *)((char *)ctx->subdiv_v + 20))[3].u = _t; }
                                ((ClipVert *)((char *)ctx->subdiv_v + 20))[2].u = u2;
                                ((ClipVert *)((char *)ctx->subdiv_v + 20))[2].v = v2_uv;
                                { register unsigned int _t __asm__("$2") = ((uv2 >> 1) & 0x7f80) | 0x40; ((ClipVert *)((char *)ctx->subdiv_v + 20))[3].v = _t; }
                                GTE_SWC2_V(20, ((ClipVert *)((char *)ctx->subdiv_v + 20))[1].rgb);
                                GTE_SWC2_V(21, ((ClipVert *)((char *)ctx->subdiv_v + 20))[2].rgb);
                                GTE_SWC2_V(22, ((ClipVert *)((char *)ctx->subdiv_v + 20))[3].rgb);
                                __asm__ volatile (
                                    "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                    "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                    "swc2 $4, %4\n\tswc2 $5, %5"
                                    : "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[3].pos.vx), "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[3].pos.vz),
                                      "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[2].pos.vx), "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[2].pos.vz),
                                      "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[0].pos.vx), "=m"(*(int *)&((ClipVert *)((char *)ctx->subdiv_v + 20))[0].pos.vz));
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
                                pkt[3] = uv0;
                                pkt[6] = uv1;
                                pkt[12] = uv2;
                                __asm__ volatile ("swl %0, 37(%1)" : : "r"(uv2), "r"(pkt) : "memory");
                                GTE_SWC2_V(20, pkt[4]);
                                GTE_SWC2_V(21, pkt[10]);
                                GTE_SWC2_V(22, pkt[7]);
                                GTE_SWC2_V(12, pkt[11]);
                                GTE_SWC2_V(13, pkt[2]);
                                GTE_SWC2_V(14, pkt[8]);
                                ADD_PRIM(ot_e, pkt);
                                pkt += 13;
                            }
                        }
                    }
                    }
                L_gt4_skip:
                    poly += 24;
                } while (count != 0);
            }
            mesh = ctx->mesh;
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    {
        void *p = draw_course_billboards(ctx, ctx->poly_ptr, mesh->n_extra1);
        draw_course_light_flares(ctx, p, mesh->n_extra2);
    }
}
