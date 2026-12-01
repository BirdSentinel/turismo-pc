#include <sys/types.h>
#include <libgte.h>
#include "gt_render.h"

#include "sky_model.h"

typedef struct {
    SVECTOR pos;
    short sx, sy;
    short u, v;
    unsigned int rgb;
    int tail_padding[3];
} SkyClipVert;

typedef struct {
    short scr_x;
    short scr_y;
    short scr_w;
    short scr_h;
    int before_clip_rgb_padding[37];
    unsigned int clip_rgb;
    int padA0;
    unsigned int clip_clut_tp;
    void *clip_ot;
    unsigned int *clip_pkt;
    int padB0;
    unsigned int *clip_pkt_out;
    short clip_nverts;
    short padBA;
    int padBC[34];
    SkyClipVert clip_v[4];  /* 0x144, 0x164, 0x184, 0x1a4 */
    int pad1C4[80];
    unsigned int *ot;
    SVECTOR *verts;
    unsigned int *pkt;
} RenderScratch;

extern signed char g_gtmain_dbg_disable_sky_flag;
extern unsigned int *g_gtmain_prim_alloc_ptr;

void clip_poly_flat(void *);
void clip_poly_g(void *);
void clip_poly_gt(void *);
void gte_set_translation(int *, volatile int *);
void gtmain_set_mv_matrix_neg_y(int, int);
void clip_poly_ft(void *);

#define UNPACK_SKY_V0(dst, verts, w0) do { \
    register unsigned int _o __asm__("$2") = (w0) & 0xfff; \
    _o <<= 3; \
    (dst) = (SVECTOR *)((char *)(verts) + _o); \
} while (0)
#define UNPACK_SKY_V1(dst, verts, w0) do { \
    register unsigned int _o __asm__("$2") = (unsigned int)(w0) >> 9; \
    _o &= 0x7ff8; \
    (dst) = (SVECTOR *)((char *)(verts) + _o); \
} while (0)
#define UNPACK_SKY_V2(dst, verts, w1) do { \
    register unsigned int _o __asm__("$2") = (w1) & 0xfff; \
    _o <<= 3; \
    (dst) = (SVECTOR *)((char *)(verts) + _o); \
} while (0)
#define UNPACK_SKY_V3(dst, verts, w1) do { \
    register unsigned int _o __asm__("$2") = (unsigned int)(w1) >> 9; \
    _o &= 0x7ff8; \
    (dst) = (SVECTOR *)((char *)(verts) + _o); \
} while (0)

#define COPY_UV3(c, uv0, uv1, uv2) do { \
    register unsigned int _u0 __asm__("$3") = (uv0); \
    register unsigned int _u1 __asm__("$4") = (uv1); \
    register unsigned int _u2 __asm__("$5") = (uv2); \
    register int _t __asm__("$2"); \
    (c)->clip_clut_tp = _u1; \
    SWL_OFF(_u0, (c), 165); \
    _t = (((_u0) << 7) & 0x7f80) | 0x40; \
    _u0 = (((_u0) >> 1) & 0x7f80) | 0x40; \
    (c)->clip_v[0].u = _t; \
    _t = (((_u1) << 7) & 0x7f80) | 0x40; \
    _u1 = (((_u1) >> 1) & 0x7f80) | 0x40; \
    (c)->clip_v[1].u = _t; \
    _t = (((_u2) >> 1) & 0x7f80) | 0x40; \
    (c)->clip_v[0].v = _u0; \
    (c)->clip_v[1].v = _u1; \
    (c)->clip_v[2].v = _t; \
    __asm__ ("" : "=r"(_u2) : "0"(_u2) : "memory"); \
    _u2 = (((_u2) << 7) & 0x7f80) | 0x40; \
    (c)->clip_v[2].u = _u2; \
} while (0)

#define COPY_UV4(c, uv0, uv1, uv2, uv3) do { \
    register unsigned int _u0 __asm__("$3") = (uv0); \
    register unsigned int _u1 __asm__("$5") = (uv1); \
    register unsigned int _u2 __asm__("$4"); \
    register unsigned int _u3 __asm__("$3"); \
    register int _t __asm__("$2"); \
    (c)->clip_clut_tp = _u1; \
    SWL_OFF(_u0, (c), 165); \
    _t = (((_u0) << 7) & 0x7f80) | 0x40; \
    _u0 = (((_u0) >> 1) & 0x7f80) | 0x40; \
    (c)->clip_v[0].u = _t; \
    _t = (((_u1) << 7) & 0x7f80) | 0x40; \
    _u1 = (((_u1) >> 1) & 0x7f80) | 0x40; \
    (c)->clip_v[0].v = _u0; \
    _u2 = (uv2); \
    (c)->clip_v[1].u = _t; \
    (c)->clip_v[1].v = _u1; \
    _u3 = (uv3); \
    _t = (((_u2) << 7) & 0x7f80) | 0x40; \
    _u2 = (((_u2) >> 1) & 0x7f80) | 0x40; \
    (c)->clip_v[3].u = _t; \
    _t = (((_u3) << 7) & 0x7f80) | 0x40; \
    _u3 = (((_u3) >> 1) & 0x7f80) | 0x40; \
    (c)->clip_v[3].v = _u2; \
    (c)->clip_v[2].u = _t; \
    (c)->clip_v[2].v = _u3; \
} while (0)

#define SKY_ADD_PRIM_3(ot, pkt, off1, off2, s1, s2) do { \
    unsigned int _tmp; \
    unsigned int _sh = (unsigned int)(pkt) << 8; \
    *(int *)((pkt) + (off1)) = (s1); \
    *(int *)((pkt) + (off2)) = (s2); \
    __asm__ volatile ("lwl %0, 2(%1)" : "=r"(_tmp) : "r"(ot)); \
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(_sh), "r"(ot) : "memory"); \
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(_tmp), "r"(pkt) : "memory"); \
} while (0)

#define SKY_ADD_PRIM_4(ot, pkt, off1, off2, off3, s1, s2, s3) do { \
    unsigned int _tmp; \
    unsigned int _sh = (unsigned int)(pkt) << 8; \
    *(int *)((pkt) + (off1)) = (s1); \
    *(int *)((pkt) + (off2)) = (s2); \
    *(int *)((pkt) + (off3)) = (s3); \
    __asm__ volatile ("lwl %0, 2(%1)" : "=r"(_tmp) : "r"(ot)); \
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(_sh), "r"(ot) : "memory"); \
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(_tmp), "r"(pkt) : "memory"); \
} while (0)

#define SKY_TRI_LOOP(tag, pkt_reg, stride, off1, off2, clip_setup, clip_fn) do { \
    __asm__ ("" : "=r"(p) : "0"(p), "r"(count)); \
    q = p; \
    if (count != 0) { \
        register SVECTOR *verts __asm__("$3"); \
        register unsigned int w0 __asm__("$4"); \
        register unsigned int w1 __asm__("$5"); \
        register SVECTOR *v0 __asm__("$22"); \
        register SVECTOR *v1 __asm__("$21"); \
        register SVECTOR *v2 __asm__("$20"); \
        register unsigned int flags __asm__("$23"); \
        __asm__ ("" : "=r"(q) : "0"(q) : "memory"); \
        verts = ctx->verts; \
        w0 = *(unsigned int *)q; \
        w1 = *(unsigned int *)(q + 4); \
        UNPACK_SKY_V0(v0, verts, w0); \
        UNPACK_SKY_V1(v1, verts, w0); \
        UNPACK_SKY_V2(v2, verts, w1); \
        flags = w0 >> 24; \
        __asm__ ("" : "=r"(count) : "0"(count)); \
        if (count != 0) do { \
            register unsigned char *pkt __asm__(pkt_reg) = q + 8; \
            unsigned int cur_flags; \
            register int h __asm__("$5"); \
            register int flg __asm__("$8"); \
            unsigned int h_half; \
            GTE_LOAD_V012(v0, v1, v2); \
            cur_flags = flags; \
            __asm__ ("" : "=r"(cur_flags) : "0"(cur_flags)); \
            count--; \
            GTE_RTPT(); \
            w0 = *(unsigned int *)(q + (stride)); \
            w1 = *(unsigned int *)(q + (stride) + 4); \
            verts = ctx->verts; \
            UNPACK_SKY_V0(v0, verts, w0); \
            UNPACK_SKY_V1(v1, verts, w0); \
            UNPACK_SKY_V2(v2, verts, w1); \
            flags = w0 >> 24; \
            __asm__ volatile ("cfc2 %0, $26" : "=r"(h)); \
            __asm__ volatile ("cfc2 %0, $31" : "=r"(flg)); \
            h_half = (unsigned int)h >> 1; \
            h = (unsigned int)h < 1024; \
            if (flg < 0) { \
                int z1, z2, z3; \
                if (h) goto _next_tri_##tag; \
                GTE_MFC2(17, z1); \
                GTE_MFC2(18, z2); \
                GTE_MFC2(19, z3); \
                if ((z1 | z2 | z3) < (int)h_half) goto _next_tri_##tag; \
            } \
            if (!h) { \
                register int minv __asm__("$2"); \
                register int x1 __asm__("$3"); \
                register int c1 __asm__("$4"); \
                register int c2 __asm__("$5"); \
                register int x2 __asm__("$6"); \
                register int maxv __asm__("$7"); \
                int lim, span, cap; \
                GTE_SWC2_V(12, *(int *)&ctx->clip_v[0].sx); \
                GTE_SWC2_V(13, *(int *)&ctx->clip_v[1].sx); \
                GTE_SWC2_V(14, *(int *)&ctx->clip_v[2].sx); \
                minv = ctx->clip_v[0].sx; \
                x1 = ctx->clip_v[1].sx; \
                x2 = ctx->clip_v[2].sx; \
                maxv = minv; \
                c1 = x1 < minv; \
                c2 = minv < x1; \
                if (c1) minv = x1; \
                if (c2) maxv = x1; \
                c1 = x2 < minv; \
                c2 = maxv < x2; \
                if (c1) minv = x2; \
                cap = 1023; \
                if (c2) maxv = x2; \
                lim = ctx->scr_w; \
                span = maxv - minv; \
                if (maxv <= 0 || minv >= lim) goto _next_tri_##tag; \
                flg |= cap - span; \
                minv = ctx->clip_v[0].sy; \
                x1 = ctx->clip_v[1].sy; \
                x2 = ctx->clip_v[2].sy; \
                maxv = minv; \
                c1 = x1 < minv; \
                c2 = minv < x1; \
                if (c1) minv = x1; \
                if (c2) maxv = x1; \
                c1 = x2 < minv; \
                c2 = maxv < x2; \
                if (c1) minv = x2; \
                cap = 511; \
                if (c2) maxv = x2; \
                lim = ctx->scr_h; \
                span = maxv - minv; \
                if (maxv <= 0 || minv >= lim) goto _next_tri_##tag; \
                flg |= cap - span; \
                if (flg < 0) { \
                    RenderScratch *c = ctx; \
                    register unsigned int *base __asm__("$4"); \
                    register unsigned int *ot_dst __asm__("$3"); \
                    unsigned int *cp; \
                    __asm__ ("" : "=r"(c) : "0"(c)); \
                    base = ctx->ot; \
                    if (cur_flags & 1) ot_dst = base; else ot_dst = base + 1; \
                    __asm__ ("" : : "r"(cur_flags)); \
                    c->clip_ot = ot_dst; \
                    cp = ctx->pkt; \
                    c->clip_nverts = 3; \
                    c->clip_pkt = cp; \
                    c->clip_rgb = *(unsigned int *)(pkt + 4); \
                    clip_setup \
                    GTE_SWC2_V(0, *(int *)&c->clip_v[0].pos.vx); \
                    GTE_SWC2_V(1, *(int *)&c->clip_v[0].pos.vz); \
                    GTE_SWC2_V(2, *(int *)&c->clip_v[1].pos.vx); \
                    GTE_SWC2_V(3, *(int *)&c->clip_v[1].pos.vz); \
                    GTE_SWC2_V(4, *(int *)&c->clip_v[2].pos.vx); \
                    GTE_SWC2_V(5, *(int *)&c->clip_v[2].pos.vz); \
                    clip_fn(c); \
                    ctx->pkt = c->clip_pkt_out; \
                    goto _next_tri_##tag; \
                } \
            } \
            { \
                register int s0 __asm__("$5"); \
                register int s1 __asm__("$7"); \
                register int s2 __asm__("$8"); \
                GTE_MFC2(12, s0); \
                GTE_MFC2(13, s1); \
                GTE_MFC2(14, s2); \
                if ((s0 & s1 & s2 & 0x80008000) == 0) { \
                    register int odd __asm__("$6") = cur_flags & 1; \
                    unsigned int *ot = ctx->ot; \
                    *(int *)(pkt + 8) = s0; \
                    if (odd == 0) ot += 1; \
                    SKY_ADD_PRIM_3(ot, pkt, off1, off2, s1, s2); \
                } \
            } \
        _next_tri_##tag: \
            q += (stride); \
        } while (count != 0); \
        __asm__ ("" : "=r"(q) : "0"(q)); \
        p = q; \
    } \
} while (0)

#define SKY_QUAD_LOOP(tag, pkt_reg, stride, off1, off2, off3, save_p, clip_setup, clip_fn) do { \
    __asm__ ("" : "=r"(p) : "0"(p), "r"(count)); \
    q = p; \
    if (count != 0) { \
        register SVECTOR *verts __asm__("$6"); \
        register unsigned int w0 __asm__("$7"); \
        register unsigned int w1 __asm__("$8"); \
        SVECTOR *v0; \
        register SVECTOR *v1 __asm__("$21"); \
        register SVECTOR *v2 __asm__("$20"); \
        register SVECTOR *v3 __asm__("$22"); \
        register unsigned int flags __asm__("$23"); \
        __asm__ ("" : "=r"(q) : "0"(q) : "memory"); \
        w0 = *(unsigned int *)q; \
        w1 = *(unsigned int *)(q + 4); \
        verts = ctx->verts; \
        UNPACK_SKY_V0(v0, verts, w0); \
        UNPACK_SKY_V1(v1, verts, w0); \
        UNPACK_SKY_V2(v2, verts, w1); \
        UNPACK_SKY_V3(v3, verts, w1); \
        flags = w0 >> 24; \
        __asm__ ("" : "=r"(count) : "0"(count)); \
        if (count != 0) do { \
            register unsigned char *pkt __asm__(pkt_reg) = q + 8; \
            register unsigned int cur_flags __asm__("$11"); \
            register int flg __asm__("$5"); \
            register unsigned int v3a __asm__("$3"); \
            register unsigned int v3b __asm__("$4"); \
            int flg2, h, h_small, z1, z2, z3, z4; \
            GTE_LOAD_V0(v0); \
            GTE_LOAD_V1(v1); \
            GTE_SWC2_V(0, *(int *)&ctx->clip_v[0].pos.vx); \
            GTE_SWC2_V(1, *(int *)&ctx->clip_v[0].pos.vz); \
            GTE_LOAD_V2(v2); \
            cur_flags = flags; \
            verts = ctx->verts; \
            GTE_RTPT(); \
            w0 = *(unsigned int *)(q + (stride)); \
            w1 = *(unsigned int *)(q + (stride) + 4); \
            v3a = *(unsigned int *)v3; \
            v3b = *((unsigned int *)v3 + 1); \
            UNPACK_SKY_V0(v0, verts, w0); \
            __asm__ volatile ("cfc2 %0, $31" : "=r"(flg)); \
            GTE_MFC2(17, z1); \
            GTE_MFC2(17, z2); \
            GTE_MFC2(18, z3); \
            GTE_SWC2_V(12, *(int *)&ctx->clip_v[0].sx); \
            __asm__ volatile (".set noreorder\n\tmtc2 %0, $0\n\tmtc2 %1, $1\n\t.set reorder" : : "r"(v3a), "r"(v3b)); \
            flags = w0 >> 24; \
            count--; \
            GTE_RTPS(); \
            UNPACK_SKY_V1(v1, verts, w0); \
            UNPACK_SKY_V2(v2, verts, w1); \
            UNPACK_SKY_V3(v3, verts, w1); \
            __asm__ volatile ("cfc2 %0, $31" : "=r"(flg2)); \
            __asm__ volatile ("cfc2 %0, $26" : "=r"(h)); \
            flg |= flg2; \
            h_small = (unsigned int)h < 1024; \
            if (flg < 0) { \
                if (h_small) goto _next_quad_##tag; \
                GTE_MFC2(19, z4); \
                __asm__ volatile ("" : : "r"(0)); \
            } \
            if (!h_small) { \
                register int minv __asm__("$3"); \
                register int x1 __asm__("$2"); \
                register int c1 __asm__("$4"); \
                register int x2 __asm__("$6"); \
                register int maxv __asm__("$7"); \
                register int c2 __asm__("$8"); \
                register int d __asm__("$2"); \
                int lim; \
                GTE_SWC2_V(12, *(int *)&ctx->clip_v[1].sx); \
                GTE_SWC2_V(13, *(int *)&ctx->clip_v[2].sx); \
                GTE_SWC2_V(14, *(int *)&ctx->clip_v[3].sx); \
                minv = ctx->clip_v[0].sx; \
                x1 = ctx->clip_v[1].sx; \
                maxv = minv; \
                c1 = x1 < minv; \
                c2 = minv < x1; \
                if (c1) minv = x1; \
                x2 = ctx->clip_v[2].sx; \
                if (c2) maxv = x1; \
                c1 = x2 < minv; \
                c2 = maxv < x2; \
                if (c1) minv = x2; \
                x1 = ctx->clip_v[3].sx; \
                if (c2) maxv = x2; \
                c1 = x1 < minv; \
                c2 = maxv < x1; \
                if (c1) minv = x1; \
                if (c2) maxv = x1; \
                lim = ctx->scr_w; \
                if (maxv <= 0 || minv >= lim) goto _next_quad_##tag; \
                d = lim - maxv; \
                d = minv | d; \
                flg |= d; \
                minv = ctx->clip_v[0].sy; \
                x1 = ctx->clip_v[1].sy; \
                maxv = minv; \
                c1 = x1 < minv; \
                c2 = minv < x1; \
                if (c1) minv = x1; \
                x2 = ctx->clip_v[2].sy; \
                if (c2) maxv = x1; \
                c1 = x2 < minv; \
                c2 = maxv < x2; \
                if (c1) minv = x2; \
                x1 = ctx->clip_v[3].sy; \
                if (c2) maxv = x2; \
                c1 = x1 < minv; \
                c2 = maxv < x1; \
                if (c1) minv = x1; \
                if (c2) maxv = x1; \
                lim = ctx->scr_h; \
                if (maxv <= 0 || minv >= lim) goto _next_quad_##tag; \
                d = lim - maxv; \
                d = minv | d; \
                flg |= d; \
                if (flg < 0) { \
                    RenderScratch *c = ctx; \
                    register unsigned int *base __asm__("$4"); \
                    register unsigned int *ot_dst __asm__("$3"); \
                    unsigned int *cp; \
                    __asm__ ("" : "=r"(c) : "0"(c)); \
                    base = ctx->ot; \
                    if (cur_flags & 1) ot_dst = base; else ot_dst = base + 1; \
                    __asm__ ("" : : "r"(cur_flags)); \
                    c->clip_ot = ot_dst; \
                    cp = ctx->pkt; \
                    c->clip_nverts = 4; \
                    c->clip_pkt = cp; \
                    c->clip_rgb = *(unsigned int *)(pkt + 4); \
                    clip_setup \
                    GTE_SWC2_V(0, *(int *)&c->clip_v[2].pos.vx); \
                    GTE_SWC2_V(1, *(int *)&c->clip_v[2].pos.vz); \
                    GTE_SWC2_V(2, *(int *)&c->clip_v[1].pos.vx); \
                    GTE_SWC2_V(3, *(int *)&c->clip_v[1].pos.vz); \
                    GTE_SWC2_V(4, *(int *)&c->clip_v[3].pos.vx); \
                    GTE_SWC2_V(5, *(int *)&c->clip_v[3].pos.vz); \
                    clip_fn(c); \
                    ctx->pkt = c->clip_pkt_out; \
                    goto _next_quad_##tag; \
                } \
            } \
            { \
                register int s0 __asm__("$6") = *(int *)&ctx->clip_v[0].sx; \
                register int s1 __asm__("$7"); \
                register int s2 __asm__("$8"); \
                int s3; \
                GTE_MFC2(12, s1); \
                GTE_MFC2(13, s2); \
                GTE_MFC2(14, s3); \
                if ((s0 & s1 & s2 & s3 & 0x80008000) == 0) { \
                    register int odd __asm__("$5") = cur_flags & 1; \
                    unsigned int *ot = ctx->ot; \
                    *(int *)(pkt + 8) = s0; \
                    if (odd == 0) ot += 1; \
                    SKY_ADD_PRIM_4(ot, pkt, off1, off2, off3, s1, s2, s3); \
                } \
            } \
        _next_quad_##tag: \
            q += (stride); \
        } while (count != 0); \
        save_p \
    } \
} while (0)

typedef struct {
    unsigned int before_verts_padding[2];
    unsigned int v[8];
} ClipVerts1A0DC;

typedef struct {
    unsigned char before_verts_padding[36];
    ClipVerts1A0DC sub;
} ClipBox1A0DC;

typedef struct {
    short nx;
    short ny;
    short d;
} Plane1A0DC;

typedef struct {
    ClipBox1A0DC *box;
    unsigned char after_box_padding[0x3e];
    short nx;
    unsigned char after_nx_padding[4];
    short ny;
    unsigned char pad4a[4];
    short d;
    unsigned char after_plane_d_padding[0x2b4];
    unsigned int *ot;
    unsigned char after_ot_padding[8];
    Plane1A0DC plane;
} RenderScratch1A0DC;

typedef struct {
    unsigned char pad[3];
    unsigned char len;
    unsigned int rgb;
    unsigned int xy0;
    unsigned int xy1;
    unsigned int xy2;
} PolyF3_1A0DC;

typedef struct {
    unsigned char pad[3];
    unsigned char len;
    unsigned int rgb;
    unsigned int xy0;
    unsigned int xy1;
    unsigned int xy2;
    unsigned int xy3;
} PolyF4_1A0DC;

int clip_box_plane_2d(ClipBox1A0DC *, Plane1A0DC *);

static inline void emit_sky_backdrop_tri(unsigned int *ot, unsigned int col, ClipVerts1A0DC *sub, int a, int b, int c)
{
    PolyF3_1A0DC *p = (PolyF3_1A0DC *)g_gtmain_prim_alloc_ptr;
    unsigned int prev_link, sh;
    g_gtmain_prim_alloc_ptr = (unsigned int *)p + 5;
    sh = (unsigned int)p << 8;
    __asm__ volatile ("lwl %0, 2(%1)" : "=r"(prev_link) : "r"(ot));
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(sh), "r"(ot) : "memory");
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(prev_link), "r"(p) : "memory");
    p->len = 4;
    p->xy0 = sub->v[a];
    p->xy1 = sub->v[b];
    p->xy2 = sub->v[c];
    p->rgb = col;
}

static inline void emit_sky_backdrop_quad(unsigned int *ot, unsigned int col, ClipVerts1A0DC *sub, int a, int b, int c, int d)
{
    PolyF4_1A0DC *p = (PolyF4_1A0DC *)g_gtmain_prim_alloc_ptr;
    unsigned int prev_link, sh;
    g_gtmain_prim_alloc_ptr = (unsigned int *)p + 6;
    sh = (unsigned int)p << 8;
    __asm__ volatile ("lwl %0, 2(%1)" : "=r"(prev_link) : "r"(ot));
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(sh), "r"(ot) : "memory");
    __asm__ volatile ("swl %0, 2(%1)" : : "r"(prev_link), "r"(p) : "memory");
    p->len = 5;
    p->xy0 = sub->v[a];
    p->xy1 = sub->v[b];
    p->xy2 = sub->v[c];
    p->xy3 = sub->v[d];
    p->rgb = col;
}

void draw_sky_backdrop(RenderScratch *ctx_in)
{
    RenderScratch1A0DC *ctx = (RenderScratch1A0DC *)ctx_in;
    SkyModel *sky = g_gtmain_active_sky_model;
    unsigned int sky_c0 = sky->fill_colors[0];
    unsigned int sky_c1 = sky->fill_colors[1];
    ClipBox1A0DC *box;
    ClipVerts1A0DC *sub;
    unsigned int *ot;
    unsigned int mask;
    unsigned int c0_f3, c0_f4, c1_f3, c1_f4;

    ctx->plane.nx = ctx->nx;
    ctx->plane.ny = ctx->ny;
    ctx->plane.d = ctx->d;

    box = ctx->box;
    sub = &box->sub;
    ot = ctx->ot + 1;

    mask = clip_box_plane_2d(box, &ctx->plane);

    if (mask < 8) {
        c0_f3 = sky_c0 & ~0x08000000;
        c0_f4 = sky_c0 | 0x08000000;
        c1_f3 = sky_c1 & ~0x08000000;
        c1_f4 = sky_c1 | 0x08000000;
    } else {
        c0_f3 = sky_c1 & ~0x08000000;
        c0_f4 = sky_c1 | 0x08000000;
        c1_f3 = sky_c0 & ~0x08000000;
        c1_f4 = sky_c0 | 0x08000000;
    }

    switch (mask) {
    case 0:
    case 15:
        emit_sky_backdrop_quad(ot, c1_f4, sub, 0, 1, 2, 3);
        break;
    case 1:
    case 14:
        emit_sky_backdrop_tri(ot, c0_f3, sub, 0, 4, 5);
        emit_sky_backdrop_tri(ot, c1_f3, sub, 5, 1, 3);
        emit_sky_backdrop_quad(ot, c1_f4, sub, 5, 4, 3, 2);
        break;
    case 2:
    case 13:
        emit_sky_backdrop_tri(ot, c0_f3, sub, 5, 1, 6);
        emit_sky_backdrop_tri(ot, c1_f3, sub, 5, 0, 2);
        emit_sky_backdrop_quad(ot, c1_f4, sub, 5, 6, 2, 3);
        break;
    case 3:
    case 12:
        emit_sky_backdrop_quad(ot, c0_f4, sub, 4, 0, 6, 1);
        emit_sky_backdrop_quad(ot, c1_f4, sub, 4, 2, 6, 3);
        break;
    case 4:
    case 11:
        emit_sky_backdrop_tri(ot, c0_f3, sub, 7, 2, 4);
        emit_sky_backdrop_tri(ot, c1_f3, sub, 7, 0, 4);
        emit_sky_backdrop_quad(ot, c1_f4, sub, 7, 0, 3, 1);
        break;
    case 5:
    case 10:
        emit_sky_backdrop_quad(ot, c0_f4, sub, 5, 0, 7, 2);
        emit_sky_backdrop_quad(ot, c1_f4, sub, 5, 1, 7, 3);
        break;
    case 7:
    case 8:
        emit_sky_backdrop_tri(ot, c1_f3, sub, 7, 6, 3);
        emit_sky_backdrop_tri(ot, c0_f3, sub, 7, 6, 1);
        emit_sky_backdrop_quad(ot, c0_f4, sub, 7, 1, 2, 0);
        break;
    case 6:
    case 9:
    default:
        break;
    }
}

void draw_sky_mesh(RenderScratch *ctx, int list_idx)
{
    if (g_gtmain_dbg_disable_sky_flag == 0) {
        SkyModel *model = g_gtmain_active_sky_model;
        register unsigned char *p __asm__("$2");
        unsigned char *q;
        int count;

        gte_set_translation((int *)ctx, 0);
        gtmain_set_mv_matrix_neg_y((int)ctx, (int)((char *)ctx + 0x40));
        {
            unsigned int *pkt = g_gtmain_prim_alloc_ptr;
            SVECTOR *mv = model->verts;
            ctx->pkt = pkt;
            ctx->verts = mv;
        }
        p = model->lists[list_idx];

        count = model->num_f3;
        SKY_TRI_LOOP(f3, "$10", 0x1c, 0x0c, 0x10, {}, clip_poly_flat);

        count = model->num_f4;
        SKY_QUAD_LOOP(f4, "$10", 0x20, 0x0c, 0x10, 0x14, { __asm__ ("" : "=r"(q) : "0"(q)); p = q; }, {}, clip_poly_flat);

        count = model->num_g3;
        SKY_TRI_LOOP(g3, "$9", 0x24, 0x10, 0x18, {
            c->clip_v[0].rgb = *(unsigned int *)(pkt + 4);
            c->clip_v[1].rgb = *(unsigned int *)(pkt + 0x0c);
            c->clip_v[2].rgb = *(unsigned int *)(pkt + 0x14);
        }, clip_poly_g);

        count = model->num_g4;
        SKY_QUAD_LOOP(g4, "$10", 0x2c, 0x10, 0x18, 0x20, { __asm__ ("" : "=r"(q) : "0"(q)); p = q; }, {
            c->clip_v[0].rgb = *(unsigned int *)(pkt + 4);
            c->clip_v[1].rgb = *(unsigned int *)(pkt + 0x0c);
            c->clip_v[3].rgb = *(unsigned int *)(pkt + 0x14);
            c->clip_v[2].rgb = *(unsigned int *)(pkt + 0x1c);
        }, clip_poly_g);

        count = model->num_ft3;
        SKY_TRI_LOOP(ft3, "$9", 0x28, 0x10, 0x18, {
            COPY_UV3(c, *(unsigned int *)(pkt + 0x0c), *(unsigned int *)(pkt + 0x14), *(unsigned int *)(pkt + 0x1c));
        }, clip_poly_ft);

        count = model->num_ft4;
        SKY_QUAD_LOOP(ft4, "$10", 0x30, 0x10, 0x18, 0x20, { __asm__ ("" : "=r"(q) : "0"(q)); p = q; }, {
            COPY_UV4(c, *(unsigned int *)(pkt + 0x0c), *(unsigned int *)(pkt + 0x14), *(unsigned int *)(pkt + 0x1c), *(unsigned int *)(pkt + 0x24));
        }, clip_poly_ft);

        count = model->num_gt3;
        SKY_TRI_LOOP(gt3, "$9", 0x30, 0x14, 0x20, {
            c->clip_v[0].rgb = *(unsigned int *)(pkt + 4);
            c->clip_v[1].rgb = *(unsigned int *)(pkt + 0x10);
            c->clip_v[2].rgb = *(unsigned int *)(pkt + 0x1c);
            COPY_UV3(c, *(unsigned int *)(pkt + 0x0c), *(unsigned int *)(pkt + 0x18), *(unsigned int *)(pkt + 0x24));
        }, clip_poly_gt);

        count = model->num_gt4;
        SKY_QUAD_LOOP(gt4, "$9", 0x3c, 0x14, 0x20, 0x2c, {}, {
            c->clip_v[0].rgb = *(unsigned int *)(pkt + 4);
            c->clip_v[1].rgb = *(unsigned int *)(pkt + 0x10);
            c->clip_v[3].rgb = *(unsigned int *)(pkt + 0x1c);
            c->clip_v[2].rgb = *(unsigned int *)(pkt + 0x28);
            COPY_UV4(c, *(unsigned int *)(pkt + 0x0c), *(unsigned int *)(pkt + 0x18), *(unsigned int *)(pkt + 0x24), *(unsigned int *)(pkt + 0x30));
        }, clip_poly_gt);

        g_gtmain_prim_alloc_ptr = ctx->pkt;
    }
}
