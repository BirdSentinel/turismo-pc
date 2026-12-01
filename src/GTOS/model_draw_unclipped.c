#include <sys/types.h>
#include <libgte.h>
#include "gt_render.h"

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
    unsigned short pad;     /* 0 */
    unsigned char u;        /* 2 */
    unsigned char v;        /* 3 */
    SVECTOR pos;            /* 4 */
    unsigned int sxy;       /* 12 */
} SubVert; /* 16 bytes */

typedef struct {
    short lead_padding[20];
    unsigned short pos_shift;   /* 40 */
    short after_pos_shift_padding[57];
    unsigned int sub_rgb0;      /* 156 */
    unsigned int sub_rgb1;      /* 160 */
    unsigned int sub_clut_tp;   /* 164 */
    unsigned int *sub_ot;       /* 168 */
    unsigned char *sub_head;    /* 172 */
    unsigned char *sub_tail;    /* 176 */
    unsigned char *sub_cur;     /* 180 */
    int sub_thresh;             /* 184 */
    unsigned short sub_max_d;   /* 188 */
    unsigned short after_sub_max_d_padding[3];
    signed char sub_idx[8];     /* 196 */
    SubVert *sub_stack[25];     /* 204..303 */
    SubVert sub_verts[36];      /* 304..879 */
    unsigned int after_sub_verts_padding[6];
    unsigned int uv_clut_base;  /* 904 */
    short flip_cull;            /* 908 */
    short after_flip_cull_padding;
    unsigned int env_mask;      /* 912 */
    unsigned int env_clut_tp;   /* 916 */
    unsigned int after_env_clut_tp_padding[2];
    unsigned int *ot;           /* 928 */
    unsigned char *pkt;         /* 932 */
    ModelHeader *model;         /* 936 */
    SVECTOR *verts;             /* 940 */
    SVECTOR *normals;           /* 944 */
    unsigned int unused_after_normals[5];
    unsigned int env_rgb3;      /* 968 */
    unsigned int env_rgb4;      /* 972 */
    unsigned int unused_after_env_rgb[4];
    unsigned char *poly_ptr;    /* 992 */
} RenderCtx;

void model_draw_unclipped(ModelHeader *model, RenderCtx *ctx_arg)
{
    register RenderCtx *ctx __asm__("$12") = ctx_arg;
    register unsigned char *stream __asm__("$2") = (unsigned char *)model->poly_stream;
    ctx->poly_ptr = stream;

    /* Loop 1: F3 */
    {
        register int count __asm__("$15") = model->num_f3;
        if (count != 0) {
            register unsigned char *poly __asm__("$14") = stream;
            register unsigned int w0 __asm__("$13") = *(unsigned int *)poly;
            register unsigned char *pkt __asm__("$6") = ctx->pkt;
            register SVECTOR *verts __asm__("$16") = ctx->verts;
            register unsigned int *ot __asm__("$22") = ctx->ot;
            register int shift __asm__("$21") = ctx->pos_shift;
            register int flip __asm__("$20") = ctx->flip_cull;
            register unsigned int env_mask __asm__("$19") = ctx->env_mask;
            register SVECTOR *v0 __asm__("$18");
            register SVECTOR *v1 __asm__("$25");
            register SVECTOR *v2 __asm__("$17");
            UNPACK_V0(v0, verts, w0);
            UNPACK_V1(v1, verts, w0);
            UNPACK_V2(v2, verts, w0);
            __asm__ ("" : "=r"(count) : "0"(count));
            if (count != 0) {
                unsigned int env_tag = 0x07000000;
                register unsigned int f3_tag __asm__("$23") = 0x04000000;
                __asm__ ("" : "=r"(env_tag), "=r"(f3_tag) : "0"(env_tag), "1"(f3_tag));
                do {
                    register unsigned int cur_w0 __asm__("$9");
                    register unsigned int w1 __asm__("$10");
                    register unsigned int w2 __asm__("$24");
                    register int z_mode __asm__("$11");
                    register int opz __asm__("$4");
                    register int sz1 __asm__("$2");
                    register int sz2 __asm__("$7");
                    register int sz3 __asm__("$8");
                    register int cmp __asm__("$3");
                    register int cull __asm__("$5");
                    unsigned int *ot_e;
                    GTE_LOAD_V012(v2, v1, v0);
                    count--;
                    cur_w0 = w0;
                    GTE_RTPT();
                    w0 = *(unsigned int *)(poly + 16);
                    w1 = *(unsigned int *)(poly + 4);
                    w2 = *(unsigned int *)(poly + 8);
                    UNPACK_V0(v0, verts, w0);
                    UNPACK_V1(v1, verts, w0);
                    z_mode = w1 >> 31;
                    GTE_NCLIP();
                    UNPACK_V2(v2, verts, w0);
                    GTE_LOAD_RGB_AND_OPZ(*(unsigned int *)(poly + 12), opz);
                    GTE_MFC2(17, sz1);
                    GTE_MFC2(18, sz2);
                    GTE_MFC2(19, sz3);
                    if (flip != 0) opz = -opz;
                    cmp = sz1 < sz2;
                    cull = opz & (int)cur_w0;
                    if (cmp == z_mode) sz1 = sz2;
                    if (cull >= 0) {
                        register unsigned int env_flag __asm__("$5") = cur_w0 & env_mask;
                        cmp = sz1 < sz3;
                        if (cmp == z_mode) sz1 = sz3;
                        sz1 = (sz1 << shift) >> 13;
                        if (sz1 >= 4096) sz1 = 4095;
                        ot_e = &ot[sz1];
                        if (env_flag != 0) {
                            EMIT_ENV_TRI(ctx, pkt, ot_e, w1, w2, env_tag);
                        }
                        *(unsigned int *)pkt = f3_tag;
                        ADD_PRIM(ot_e, pkt);
                        GTE_SWC2_V(12, *(unsigned int *)(pkt + 16));
                        GTE_SWC2_V(13, *(unsigned int *)(pkt + 12));
                        GTE_SWC2_V(14, *(unsigned int *)(pkt + 8));
                        GTE_SWC2_V(6, *(unsigned int *)(pkt + 4));
                        pkt += 20;
                    }
                    poly += 16;
                } while (count != 0);
            }
            model = ctx->model;
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    /* Loop 2: F4 */
    {
        register int count __asm__("$17") = model->num_f4;
        register unsigned char *poly __asm__("$16") = ctx->poly_ptr;
        if (count != 0) {
            register unsigned int w0 __asm__("$14") = *(unsigned int *)poly;
            register unsigned char *pkt __asm__("$6") = ctx->pkt;
            register SVECTOR *verts __asm__("$3") = ctx->verts;
            register int flip __asm__("$21") = ctx->flip_cull;
            register SVECTOR *v0 __asm__("$20");
            register SVECTOR *v1 __asm__("$19");
            register SVECTOR *v2 __asm__("$18");
            UNPACK_V0(v0, verts, w0);
            UNPACK_V1(v1, verts, w0);
            UNPACK_V2(v2, verts, w0);
            __asm__ ("" : "=r"(count) : "0"(count));
            while (count != 0) {
                register unsigned int cur_w0 __asm__("$15");
                register unsigned int w1 __asm__("$11");
                register unsigned int w2 __asm__("$24");
                register unsigned int v3_0 __asm__("$4");
                register unsigned int v3_1 __asm__("$5");
                register int opz1 __asm__("$5");
                register int opz2 __asm__("$3");
                register int sz1 __asm__("$4");
                register int sz2 __asm__("$9");
                register int sz3 __asm__("$10");
                register int sz4 __asm__("$8");
                register int z_mode __asm__("$3");
                register int shift __asm__("$13");
                register int cmp __asm__("$2");
                register unsigned int *ot __asm__("$25");
                register unsigned int *ot_e __asm__("$8");
                register unsigned int env_flag __asm__("$7");
                SVECTOR *v3;
                GTE_LOAD_V012(v1, v2, v0);
                verts = ctx->verts;
                __asm__ volatile ("" : "=r"(verts) : "0"(verts));
                cur_w0 = w0;
                GTE_RTPT();
                w1 = *(unsigned int *)(poly + 4);
                w0 = *(unsigned int *)(poly + 16);
                v3 = &verts[w1 & 0x1ff];
                v3_0 = *(unsigned int *)v3;
                v3_1 = *((unsigned int *)v3 + 1);
                GTE_NCLIP();
                UNPACK_V0(v0, verts, w0);
                UNPACK_V1(v1, verts, w0);
                __asm__ volatile (
                    ".set noreorder\n\t"
                    "mtc2 %1, $0\n\t"
                    "mtc2 %2, $1\n\t"
                    "mfc2 %0, $24\n\t"
                    ".set reorder"
                    : "=r"(opz1) : "r"(v3_0), "r"(v3_1));
                GTE_SWC2_V(12, ctx->sub_verts[1].sxy);
                GTE_MFC2(17, sz1);
                GTE_MFC2(18, sz2);
                GTE_MFC2(19, sz3);
                ot = ctx->ot;
                shift = ctx->pos_shift;
                GTE_RTPS();
                w2 = *(unsigned int *)(poly + 8);
                __asm__ volatile ("" : "=r"(w2) : "0"(w2));
                UNPACK_V2(v2, verts, w0);
                GTE_LWC2(6, *(unsigned int *)(poly + 12));
                z_mode = w1 >> 31;
                GTE_MFC2(19, sz4);
                env_flag = ctx->env_mask;
                __asm__ volatile ("" : "=r"(env_flag) : "0"(env_flag));
                cmp = sz1 < sz2;
                GTE_NCLIP();
                count--;
                if (cmp == z_mode) sz1 = sz2;
                env_flag &= cur_w0;
                cmp = sz1 < sz3;
                if (cmp == z_mode) sz1 = sz3;
                opz1 = -opz1;
                cmp = sz1 < sz4;
                if (cmp == z_mode) sz1 = sz4;
                GTE_MFC2(24, opz2);
                sz1 <<= shift;
                if (flip != 0) {
                    opz1 = -opz1;
                    opz2 = -opz2;
                }
                {
                    register int cull __asm__("$2") = (opz2 & opz1) & (int)cur_w0;
                    if (cull >= 0) {
                        register unsigned int ot_off __asm__("$2");
                        sz1 >>= 13;
                        if (sz1 >= 4096) sz1 = 4095;
                        ot_off = sz1 << 2;
                        ot_e = (unsigned int *)((char *)ot + ot_off);
                        if (env_flag != 0) {
                            EMIT_ENV_QUAD(ctx, pkt, ot_e, w1, w2);
                        }
                        *(unsigned int *)pkt = 0x05000000;
                        ADD_PRIM(ot_e, pkt);
                        {
                            unsigned int quad_sxy = ctx->sub_verts[1].sxy;
                            GTE_SWC2_V(12, *(unsigned int *)(pkt + 20));
                            GTE_SWC2_V(13, *(unsigned int *)(pkt + 8));
                            GTE_SWC2_V(14, *(unsigned int *)(pkt + 16));
                            *(unsigned int *)(pkt + 12) = quad_sxy;
                            GTE_SWC2_V(6, *(unsigned int *)(pkt + 4));
                        }
                        pkt += 24;
                    }
                }
                poly += 16;
            }
            model = ctx->model;
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    /* Loop 3: G3 */
    {
        register int count __asm__("$15") = model->num_g3;
        register unsigned char *poly __asm__("$13") = ctx->poly_ptr;
        if (count != 0) {
            register unsigned int w0 __asm__("$14") = *(unsigned int *)poly;
            register unsigned char *pkt __asm__("$6") = ctx->pkt;
            register SVECTOR *verts __asm__("$16") = ctx->verts;
            register unsigned int *ot __asm__("$22") = ctx->ot;
            register int shift __asm__("$21") = ctx->pos_shift;
            register int flip __asm__("$20") = ctx->flip_cull;
            register unsigned int env_mask __asm__("$19") = ctx->env_mask;
            register SVECTOR *v0 __asm__("$18");
            register SVECTOR *v1 __asm__("$25");
            register SVECTOR *v2 __asm__("$17");
            UNPACK_V0(v0, verts, w0);
            UNPACK_V1(v1, verts, w0);
            UNPACK_V2(v2, verts, w0);
            __asm__ ("" : "=r"(count) : "0"(count));
            if (count != 0) {
                register unsigned int env_tag __asm__("$23") = 0x07000000;
                __asm__ ("" : "=r"(env_tag) : "0"(env_tag));
                do {
                    register unsigned int cur_w0 __asm__("$9");
                    register unsigned int w1 __asm__("$10");
                    register unsigned int w2 __asm__("$24");
                    register int z_mode __asm__("$11");
                    register int opz __asm__("$4");
                    register int sz1 __asm__("$2");
                    register int sz2 __asm__("$7");
                    register int sz3 __asm__("$8");
                    register int cmp __asm__("$3");
                    register int cull __asm__("$5");
                    unsigned int *ot_e;
                    GTE_LOAD_V012(v2, v1, v0);
                    count--;
                    cur_w0 = w0;
                    GTE_RTPT();
                    w0 = *(unsigned int *)(poly + 24);
                    w1 = *(unsigned int *)(poly + 4);
                    w2 = *(unsigned int *)(poly + 8);
                    UNPACK_V0(v0, verts, w0);
                    UNPACK_V1(v1, verts, w0);
                    z_mode = w1 >> 31;
                    GTE_NCLIP();
                    UNPACK_V2(v2, verts, w0);
                    GTE_LOAD_RGB_AND_OPZ(*(unsigned int *)(poly + 12), opz);
                    GTE_MFC2(17, sz1);
                    GTE_MFC2(18, sz2);
                    GTE_MFC2(19, sz3);
                    if (flip != 0) opz = -opz;
                    cmp = sz1 < sz2;
                    cull = opz & (int)cur_w0;
                    if (cmp == z_mode) sz1 = sz2;
                    if (cull >= 0) {
                        register unsigned int env_flag __asm__("$5") = cur_w0 & env_mask;
                        cmp = sz1 < sz3;
                        if (cmp == z_mode) sz1 = sz3;
                        sz1 = (sz1 << shift) >> 13;
                        if (sz1 >= 4096) sz1 = 4095;
                        ot_e = &ot[sz1];
                        if (env_flag != 0) {
                            EMIT_ENV_TRI(ctx, pkt, ot_e, w1, w2, env_tag);
                        }
                        GTE_LWC2(20, *(unsigned int *)(poly + 16));
                        GTE_LWC2(21, *(unsigned int *)(poly + 20));
                        *(unsigned int *)pkt = 0x06000000;
                        ADD_PRIM(ot_e, pkt);
                        GTE_SWC2_V(12, *(unsigned int *)(pkt + 24));
                        GTE_SWC2_V(13, *(unsigned int *)(pkt + 16));
                        GTE_SWC2_V(14, *(unsigned int *)(pkt + 8));
                        GTE_SWC2_V(6, *(unsigned int *)(pkt + 4));
                        GTE_SWC2_V(20, *(unsigned int *)(pkt + 12));
                        GTE_SWC2_V(21, *(unsigned int *)(pkt + 20));
                        pkt += 28;
                    }
                    poly += 24;
                } while (count != 0);
            }
            model = ctx->model;
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    /* Loop 4: G4 */
    {
        register int count __asm__("$17") = model->num_g4;
        register unsigned char *poly __asm__("$10") = ctx->poly_ptr;
        if (count != 0) {
            register unsigned int w0 __asm__("$24") = *(unsigned int *)poly;
            register unsigned char *pkt __asm__("$6") = ctx->pkt;
            register SVECTOR *verts __asm__("$3") = ctx->verts;
            register int flip __asm__("$21") = ctx->flip_cull;
            register SVECTOR *v0 __asm__("$20");
            register SVECTOR *v1 __asm__("$19");
            register SVECTOR *v2 __asm__("$18");
            UNPACK_V0(v0, verts, w0);
            UNPACK_V1(v1, verts, w0);
            UNPACK_V2(v2, verts, w0);
            __asm__ ("" : "=r"(count) : "0"(count));
            while (count != 0) {
                register unsigned int cur_w0 __asm__("$15");
                register unsigned int w1 __asm__("$13");
                register unsigned int w2 __asm__("$25");
                register unsigned int v3_0 __asm__("$4");
                register unsigned int v3_1 __asm__("$5");
                register int opz1 __asm__("$5");
                register int opz2 __asm__("$3");
                register int sz1 __asm__("$4");
                register int sz2 __asm__("$9");
                register int sz3 __asm__("$11");
                register int sz4 __asm__("$8");
                register int z_mode __asm__("$3");
                register int shift __asm__("$14");
                register int cmp __asm__("$2");
                register unsigned int *ot __asm__("$16");
                register unsigned int *ot_e __asm__("$8");
                register unsigned int env_flag __asm__("$7");
                SVECTOR *v3;
                GTE_LOAD_V012(v1, v2, v0);
                verts = ctx->verts;
                __asm__ volatile ("" : "=r"(verts) : "0"(verts));
                cur_w0 = w0;
                GTE_RTPT();
                w1 = *(unsigned int *)(poly + 4);
                w0 = *(unsigned int *)(poly + 28);
                v3 = &verts[w1 & 0x1ff];
                v3_0 = *(unsigned int *)v3;
                v3_1 = *((unsigned int *)v3 + 1);
                GTE_NCLIP();
                UNPACK_V0(v0, verts, w0);
                UNPACK_V1(v1, verts, w0);
                __asm__ volatile (
                    ".set noreorder\n\t"
                    "mtc2 %1, $0\n\t"
                    "mtc2 %2, $1\n\t"
                    "mfc2 %0, $24\n\t"
                    ".set reorder"
                    : "=r"(opz1) : "r"(v3_0), "r"(v3_1));
                GTE_SWC2_V(12, ctx->sub_verts[1].sxy);
                GTE_MFC2(17, sz1);
                GTE_MFC2(18, sz2);
                GTE_MFC2(19, sz3);
                ot = ctx->ot;
                shift = ctx->pos_shift;
                GTE_RTPS();
                w2 = *(unsigned int *)(poly + 8);
                __asm__ volatile ("" : "=r"(w2) : "0"(w2));
                UNPACK_V2(v2, verts, w0);
                GTE_LWC2(6, *(unsigned int *)(poly + 12));
                z_mode = w1 >> 31;
                GTE_MFC2(19, sz4);
                env_flag = ctx->env_mask;
                __asm__ volatile ("" : "=r"(env_flag) : "0"(env_flag));
                cmp = sz1 < sz2;
                GTE_NCLIP();
                count--;
                if (cmp == z_mode) sz1 = sz2;
                env_flag &= cur_w0;
                cmp = sz1 < sz3;
                if (cmp == z_mode) sz1 = sz3;
                opz1 = -opz1;
                cmp = sz1 < sz4;
                if (cmp == z_mode) sz1 = sz4;
                GTE_MFC2(24, opz2);
                sz1 <<= shift;
                if (flip != 0) {
                    opz1 = -opz1;
                    opz2 = -opz2;
                }
                {
                    register int cull __asm__("$2") = (opz2 & opz1) & (int)cur_w0;
                    if (cull >= 0) {
                        register unsigned int ot_off __asm__("$2");
                        sz1 >>= 13;
                        if (sz1 >= 4096) sz1 = 4095;
                        ot_off = sz1 << 2;
                        ot_e = (unsigned int *)((char *)ot + ot_off);
                        if (env_flag != 0) {
                            EMIT_ENV_QUAD(ctx, pkt, ot_e, w1, w2);
                        }
                        GTE_LWC2(20, *(unsigned int *)(poly + 16));
                        GTE_LWC2(21, *(unsigned int *)(poly + 20));
                        GTE_LWC2(22, *(unsigned int *)(poly + 24));
                        *(unsigned int *)pkt = 0x08000000;
                        ADD_PRIM(ot_e, pkt);
                        {
                            unsigned int quad_sxy = ctx->sub_verts[1].sxy;
                            GTE_SWC2_V(12, *(unsigned int *)(pkt + 32));
                            GTE_SWC2_V(13, *(unsigned int *)(pkt + 8));
                            GTE_SWC2_V(14, *(unsigned int *)(pkt + 24));
                            *(unsigned int *)(pkt + 16) = quad_sxy;
                            GTE_SWC2_V(6, *(unsigned int *)(pkt + 4));
                            GTE_SWC2_V(20, *(unsigned int *)(pkt + 12));
                            GTE_SWC2_V(21, *(unsigned int *)(pkt + 28));
                            GTE_SWC2_V(22, *(unsigned int *)(pkt + 20));
                        }
                        pkt += 36;
                    }
                }
                poly += 28;
            }
            model = ctx->model;
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    /* Loop 5: FT3 */
    {
        register int count __asm__("$17") = model->num_ft3;
        register unsigned char *poly __asm__("$16") = ctx->poly_ptr;
        if (count != 0) {
            register unsigned char *pkt __asm__("$6") = ctx->pkt;
            register unsigned int *ot __asm__("$25") = ctx->ot;
            register SVECTOR *verts __asm__("$13") = ctx->verts;
            register int shift __asm__("$20") = ctx->pos_shift;
            register int flip __asm__("$19") = ctx->flip_cull;
            register unsigned int w0 __asm__("$24") = *(unsigned int *)poly;
            register unsigned int env_mask __asm__("$18") = ctx->env_mask;
            register SVECTOR *v0 __asm__("$23");
            register SVECTOR *v1 __asm__("$22");
            register SVECTOR *v2 __asm__("$21");
            UNPACK_V0(v0, verts, w0);
            UNPACK_V1(v1, verts, w0);
            UNPACK_V2(v2, verts, w0);
            __asm__ ("" : "=r"(count) : "0"(count));
            if (count != 0) {
                unsigned int ft3_tag = 0x07000000;
                __asm__ ("" : "=r"(ft3_tag) : "0"(ft3_tag));
                do {
                    register unsigned int cur_w0 __asm__("$9");
                    register unsigned int w1 __asm__("$11");
                    register unsigned int w2 __asm__("$14");
                    register unsigned int env_flag __asm__("$15");
                    register int z_mode __asm__("$10");
                    register int opz __asm__("$8");
                    register int sz1 __asm__("$2");
                    register int sz2 __asm__("$5");
                    register int sz3 __asm__("$7");
                    register int cmp __asm__("$3");
                    register int cull __asm__("$4");
                    register unsigned int *ot_e __asm__("$9");
                    GTE_LOAD_V012(v2, v1, v0);
                    count--;
                    cur_w0 = w0;
                    GTE_RTPT();
                    w0 = *(unsigned int *)(poly + 28);
                    w1 = *(unsigned int *)(poly + 4);
                    w2 = *(unsigned int *)(poly + 8);
                    UNPACK_V0(v0, verts, w0);
                    UNPACK_V1(v1, verts, w0);
                    z_mode = w1 >> 31;
                    GTE_NCLIP();
                    UNPACK_V2(v2, verts, w0);
                    GTE_LOAD_RGB_AND_OPZ(*(unsigned int *)(poly + 12), opz);
                    GTE_MFC2(17, sz1);
                    GTE_MFC2(18, sz2);
                    GTE_MFC2(19, sz3);
                    if (flip != 0) opz = -opz;
                    cmp = sz1 < sz2;
                    cull = opz & (int)cur_w0;
                    if (cmp == z_mode) sz1 = sz2;
                    if (cull >= 0) {
                        cmp = sz1 < sz3;
                        env_flag = cur_w0 & env_mask;
                        if (cmp == z_mode) sz1 = sz3;
                        sz1 <<= shift;
                        if (opz < 0) opz = -opz;
                        sz1 >>= 13;
                        if (sz1 >= 4096) sz1 = 4095;
                        ot_e = &ot[sz1];
                        if (env_flag != 0) {
                            __asm__ volatile (
                                "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                "swc2 $4, %4\n\tswc2 $5, %5"
                                : "=m"(*(int *)&ctx->sub_verts[2].pos.vx), "=m"(*(int *)&ctx->sub_verts[2].pos.vz),
                                  "=m"(*(int *)&ctx->sub_verts[1].pos.vx), "=m"(*(int *)&ctx->sub_verts[1].pos.vz),
                                  "=m"(*(int *)&ctx->sub_verts[0].pos.vx), "=m"(*(int *)&ctx->sub_verts[0].pos.vz));
                            EMIT_ENV_TRI(ctx, pkt, ot_e, w1, w2, ft3_tag);
                        }
                        {
                            register unsigned int uv0 __asm__("$4") = *(unsigned int *)(poly + 16);
                            register unsigned int base __asm__("$2") = ctx->uv_clut_base;
                            register unsigned int uv1 __asm__("$5") = *(unsigned int *)(poly + 20);
                            register unsigned int uv2 __asm__("$7") = *(unsigned int *)(poly + 24);
                            register int small __asm__("$2");
                            __asm__ volatile ("" : "=r"(uv0), "=r"(base), "=r"(uv1), "=r"(uv2) : "0"(uv0), "1"(base), "2"(uv1), "3"(uv2));
                            uv0 += base;
                            __asm__ volatile ("" : "=r"(uv0) : "0"(uv0));
                            small = opz < 800;
                            if (!small) {
                                register int depth __asm__("$14");
                                register SubVert **stk __asm__("$13");
                                register SubVert *vp __asm__("$9");
                                register SubVert *c0 __asm__("$11");
                                register SubVert *c1 __asm__("$10");
                                register SubVert *c2 __asm__("$8");
                                register int i __asm__("$6");
                                ctx->sub_max_d = 5;
                                ctx->sub_ot = ot_e;
                                ctx->sub_head = pkt;
                                ctx->sub_thresh = 1152;
                                *(unsigned short *)&ctx->sub_verts[0].u = uv0;
                                *(unsigned short *)&ctx->sub_verts[1].u = uv1;
                                *(unsigned short *)&ctx->sub_verts[2].u = uv2;
                                if (env_flag == 0) {
                                    __asm__ volatile (
                                        "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                        "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                        "swc2 $4, %4\n\tswc2 $5, %5"
                                        : "=m"(*(int *)&ctx->sub_verts[2].pos.vx), "=m"(*(int *)&ctx->sub_verts[2].pos.vz),
                                          "=m"(*(int *)&ctx->sub_verts[1].pos.vx), "=m"(*(int *)&ctx->sub_verts[1].pos.vz),
                                          "=m"(*(int *)&ctx->sub_verts[0].pos.vx), "=m"(*(int *)&ctx->sub_verts[0].pos.vz));
                                }
                                GTE_SWC2_V(6, ctx->sub_rgb0);
                                ctx->sub_clut_tp = uv1;
                                SWL_OFF(uv0, ctx, 165);
                                GTE_SWC2_V(12, ctx->sub_verts[2].sxy);
                                GTE_SWC2_V(13, ctx->sub_verts[1].sxy);
                                GTE_SWC2_V(14, ctx->sub_verts[0].sxy);

                                depth = 0;
                                stk = ctx->sub_stack;
                                {
                                    unsigned char *hd = ctx->sub_head;
                                    stk[0] = &ctx->sub_verts[0];
                                    stk[1] = &ctx->sub_verts[1];
                                    stk[2] = &ctx->sub_verts[2];
                                    vp = &ctx->sub_verts[3];
                                    ctx->sub_tail = hd;
                                    ctx->sub_cur = hd;
                                }
                                ctx->sub_rgb1 = ctx->sub_rgb0 | 0x08000000;

                            tri_top:
                                {
                                    register SubVert *p0 __asm__("$6");
                                    register SubVert *p1 __asm__("$8");
                                    register SubVert *p2 __asm__("$7");
                                    register int a __asm__("$5");
                                    register int b __asm__("$3");
                                    register int c __asm__("$4");
                                    int ab, bc, ca;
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
                                    __asm__ volatile (
                                        ".set noreorder\n\t"
                                        "lwc2 $0, 4(%0)\n\t"
                                        "lwc2 $1, 8(%0)\n\t"
                                        "lwc2 $2, 20(%0)\n\t"
                                        "lwc2 $3, 24(%0)\n\t"
                                        "lwc2 $4, 36(%0)\n\t"
                                        "lwc2 $5, 40(%0)\n\t"
                                        ".set reorder"
                                        : : "r"(vp));
                                    a = p0->u; b = p1->u;
                                    GTE_RTPT();
                                    c = p2->u;
                                    ab = (a + b) >> 1; bc = (b + c) >> 1; ca = (c + a) >> 1;
                                    vp[0].u = ab; vp[1].u = bc; vp[2].u = ca;
                                    a = p0->v; b = p1->v; c = p2->v;
                                    ab = (a + b) >> 1; bc = (b + c) >> 1; ca = (c + a) >> 1;
                                    vp[0].v = ab; vp[1].v = bc; vp[2].v = ca;
                                    GTE_SWC2_V(12, vp[0].sxy);
                                    GTE_SWC2_V(13, vp[1].sxy);
                                    GTE_SWC2_V(14, vp[2].sxy);
                                }

                                {
                                    register unsigned char *cp __asm__("$5");
                                    register int ft3_words __asm__("$15");
                                    register unsigned int rgb __asm__("$11");
                                    register unsigned int clut __asm__("$10");
                                    register unsigned int tpage __asm__("$8");
                                    __asm__ volatile (
                                        "lw %0, 180(%2)\n\t"
                                        "addiu %1, $0, 7"
                                        : "=r"(cp), "=r"(ft3_words) : "r"(ctx));
                                    rgb = ctx->sub_rgb0;
                                    __asm__ volatile ("" : "=r"(rgb) : "0"(rgb));
                                    LWL_OFF(clut, ctx, 165);
                                    tpage = ctx->sub_clut_tp;
                                    __asm__ volatile ("" : "=r"(tpage) : "0"(tpage));
                                    i = 2;
                                    {
                                        register int prev __asm__("$4") = 1;
                                        do {
                                            SubVert *va = stk[i];
                                            register SubVert *vm __asm__("$3");
                                            register SubVert *vb __asm__("$2");
                                            unsigned int uv_c, next_sh;
                                            int area;
                                            if (prev < 0) prev = 2;
                                            {
                                                register unsigned int _vmo __asm__("$3") = prev << 4;
                                                vm = (SubVert *)((char *)vp + _vmo);
                                            }
                                            {
                                                register unsigned int _vbo __asm__("$2") = prev << 2;
                                                vb = *(SubVert **)(_vbo + (unsigned int)stk);
                                            }
                                            GTE_LWC2(12, va->sxy);
                                            GTE_LWC2(13, vm->sxy);
                                            GTE_LWC2(14, vb->sxy);
                                            cp[3] = ft3_words;
                                            LWR_NEW(uv_c, vb, 2);
                                            GTE_NCLIP();
                                            LWR_OFF(clut, va, 2);
                                            *(unsigned int *)(cp + 28) = uv_c;
                                            LWR_OFF(tpage, vm, 2);
                                            *(unsigned int *)(cp + 12) = clut;
                                            *(unsigned int *)(cp + 20) = tpage;
                                            next_sh = (unsigned int)(cp + 32) << 8;
                                            SWL_OFF(next_sh, cp, 2);
                                            GTE_MFC2(24, area);
                                            GTE_SWC2(12, *(unsigned int *)(cp + 8));
                                            GTE_SWC2(13, *(unsigned int *)(cp + 16));
                                            if (area != 0) {
                                                GTE_SWC2_V(14, *(unsigned int *)(cp + 24));
                                                *(unsigned int *)(cp + 4) = rgb;
                                                ctx->sub_tail = cp;
                                                cp += 32;
                                            }
                                            i--;
                                            prev = i - 1;
                                        } while (i >= 0);
                                    }
                                    ctx->sub_cur = cp;
                                }

                                i = 3;
                            tri_pop:
                                {
                                    register int three __asm__("$15") = 3;
                                    register int prev __asm__("$5");
                                    __asm__ volatile ("" : "=r"(three) : "0"(three));
                                    prev = i - 1;
                                    if (i >= 0) {
                                        do {
                                            register unsigned char *cp __asm__("$4");
                                            register unsigned int clut __asm__("$2");
                                            register unsigned int tpage __asm__("$3");
                                            register int area __asm__("$2");
                                            register int max_d __asm__("$7");
                                            register int thresh __asm__("$5");
                                            register int can_sub __asm__("$7");
                                            register int lt __asm__("$5");
                                            if (i == three) {
                                                c0 = &vp[0];
                                                c1 = &vp[1];
                                                c2 = &vp[2];
                                            } else {
                                                {
                                                    register unsigned int ioff __asm__("$2") = (unsigned int)(i << 2);
                                                    register SubVert **spp __asm__("$2") = (SubVert **)(ioff + (unsigned int)stk);
                                                    c0 = *spp;
                                                }
                                                {
                                                    register unsigned int o1 __asm__("$2") = (unsigned int)(i << 4);
                                                    c1 = (SubVert *)((char *)vp + o1);
                                                }
                                                if (prev < 0) prev = 2;
                                                {
                                                    register unsigned int o2 __asm__("$2") = (unsigned int)(prev << 4);
                                                    c2 = (SubVert *)((char *)vp + o2);
                                                }
                                            }
                                            i--;
                                            GTE_LWC2(12, c1->sxy);
                                            GTE_LWC2(13, c0->sxy);
                                            GTE_LWC2(14, c2->sxy);
                                            max_d = ctx->sub_max_d;
                                            thresh = ctx->sub_thresh;
                                            GTE_NCLIP();
                                            cp = ctx->sub_cur;
                                            can_sub = depth < max_d;
                                            LWL_OFF(clut, ctx, 165);
                                            tpage = ctx->sub_clut_tp;
                                            LWR_OFF(clut, c1, 2);
                                            LWR_OFF(tpage, c0, 2);
                                            *(unsigned int *)(cp + 12) = clut;
                                            *(unsigned int *)(cp + 20) = tpage;
                                            GTE_MFC2(24, area);
                                            GTE_SWC2(12, *(unsigned int *)(cp + 8));
                                            GTE_SWC2(13, *(unsigned int *)(cp + 16));
                                            if (area < 0) area = -area;
                                            __asm__ volatile ("");
                                            lt = area < thresh;
                                            GTE_SWC2(14, *(unsigned int *)(cp + 24));
                                            if (!lt && can_sub) {
                                                goto tri_push;
                                            }
                                            {
                                                register unsigned int rgb0 __asm__("$2") = ctx->sub_rgb0;
                                                register int ft3_words __asm__("$2");
                                                LWR_OFF(tpage, c2, 2);
                                                *(unsigned int *)(cp + 4) = rgb0;
                                                ft3_words = 7;
                                                __asm__ volatile ("" : "=r"(ft3_words) : "0"(ft3_words));
                                                *(unsigned int *)(cp + 28) = tpage;
                                                {
                                                    unsigned char *np = cp + 32;
                                                    unsigned int nsh;
                                                    cp[3] = ft3_words;
                                                    nsh = (unsigned int)np << 8;
                                                    SWL_OFF(nsh, cp, 2);
                                                    prev = i - 1;
                                                    ctx->sub_tail = cp;
                                                    ctx->sub_cur = np;
                                                }
                                            }
                                        } while (i >= 0);
                                    }
                                }
                                depth--;
                                i = ctx->sub_idx[depth];
                                stk -= 3;
                                vp -= 3;
                                if (depth >= 0) goto tri_pop;
                                {
                                    unsigned int hsh = (unsigned int)ctx->sub_head << 8;
                                    unsigned int *sot = ctx->sub_ot;
                                    unsigned char *tail = ctx->sub_tail;
                                    unsigned int old;
                                    LWL_OFF(old, sot, 2);
                                    SWL_OFF(hsh, sot, 2);
                                    SWL_OFF(old, tail, 2);
                                }
                                pkt = ctx->sub_cur;
                                ot = ctx->ot;
                                __asm__ volatile ("lw %0, 940(%1)" : "=r"(verts) : "r"(ctx));
                                shift = ctx->pos_shift;
                                flip = ctx->flip_cull;
                                env_mask = ctx->env_mask;
                                goto tri_done;
                            tri_push:
                                {
                                    register RenderCtx *idxctx __asm__("$2") = (RenderCtx *)((char *)ctx + depth);
                                    __asm__ volatile ("" : "=r"(idxctx) : "0"(idxctx));
                                    __asm__ volatile ("addiu %0, %0, 12" : "=r"(stk) : "0"(stk));
                                    vp += 3;
                                    depth++;
                                    idxctx->sub_idx[0] = i;
                                    stk[0] = c0;
                                    stk[1] = c1;
                                    stk[2] = c2;
                                }
                                goto tri_top;
                            tri_done:;
                            } else {
                                *(unsigned int *)pkt = ft3_tag;
                                ADD_PRIM(ot_e, pkt);
                                *(unsigned int *)(pkt + 12) = uv0;
                                *(unsigned int *)(pkt + 20) = uv1;
                                *(unsigned int *)(pkt + 28) = uv2;
                                GTE_SWC2_V(12, *(unsigned int *)(pkt + 24));
                                GTE_SWC2_V(13, *(unsigned int *)(pkt + 16));
                                GTE_SWC2_V(14, *(unsigned int *)(pkt + 8));
                                GTE_SWC2_V(6, *(unsigned int *)(pkt + 4));
                                pkt += 32;
                            }
                        }
                    }
                    poly += 28;
                } while (count != 0);
            }
            model = ctx->model;
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    /* Loop 6: FT4 */
    {
        register int count __asm__("$18") = model->num_ft4;
        register unsigned char *poly __asm__("$24") = ctx->poly_ptr;
        if (count != 0) {
            register unsigned int w0 __asm__("$17") = *(unsigned int *)poly;
            register unsigned char *pkt __asm__("$6") = ctx->pkt;
            register SVECTOR *verts __asm__("$3") = ctx->verts;
            register int flip __asm__("$22") = ctx->flip_cull;
            register SVECTOR *v0 __asm__("$21");
            register SVECTOR *v1 __asm__("$20");
            register SVECTOR *v2 __asm__("$19");
            UNPACK_V0(v0, verts, w0);
            UNPACK_V1(v1, verts, w0);
            UNPACK_V2(v2, verts, w0);
            __asm__ ("" : "=r"(count) : "0"(count));
            while (count != 0) {
                register unsigned int cur_w0 __asm__("$13");
                register unsigned int w1 __asm__("$11");
                register unsigned int w2 __asm__("$15");
                register unsigned int v3_0 __asm__("$4");
                register unsigned int v3_1 __asm__("$5");
                register int opz1 __asm__("$5");
                register int opz2 __asm__("$2");
                register int abs_area __asm__("$7");
                register int sz1 __asm__("$4");
                register int sz2 __asm__("$8");
                register int sz3 __asm__("$9");
                register int sz4 __asm__("$7");
                register int z_mode __asm__("$2");
                register int shift __asm__("$10");
                register int cmp __asm__("$3");
                register unsigned int *ot __asm__("$16");
                register unsigned int *ot_e __asm__("$8");
                register unsigned int env_flag __asm__("$14");
                SVECTOR *v3;
                __asm__ volatile (
                    ".set noreorder\n\t"
                    "lwc2 $0, 0(%0)\n\t"
                    "lwc2 $1, 4(%0)\n\t"
                    "lwc2 $2, 0(%1)\n\t"
                    "lwc2 $3, 4(%1)\n\t"
                    ".set reorder"
                    : : "r"(v1), "r"(v2));
                GTE_SWC2_V(0, *(int *)&ctx->sub_verts[1].pos.vx);
                GTE_SWC2_V(1, *(int *)&ctx->sub_verts[1].pos.vz);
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
                GTE_NCLIP();
                UNPACK_V0(v0, verts, w0);
                UNPACK_V1(v1, verts, w0);
                __asm__ volatile (
                    ".set noreorder\n\t"
                    "mtc2 %1, $0\n\t"
                    "mtc2 %2, $1\n\t"
                    "mfc2 %0, $24\n\t"
                    ".set reorder"
                    : "=r"(opz1) : "r"(v3_0), "r"(v3_1));
                GTE_SWC2_V(12, ctx->sub_verts[1].sxy);
                GTE_MFC2(17, sz1);
                GTE_MFC2(18, sz2);
                GTE_MFC2(19, sz3);
                ot = ctx->ot;
                shift = ctx->pos_shift;
                GTE_RTPS();
                w2 = *(unsigned int *)(poly + 8);
                __asm__ volatile ("" : "=r"(w2) : "0"(w2));
                UNPACK_V2(v2, verts, w0);
                GTE_LWC2(6, *(unsigned int *)(poly + 12));
                z_mode = w1 >> 31;
                GTE_MFC2(19, sz4);
                env_flag = ctx->env_mask;
                __asm__ volatile ("" : "=r"(env_flag) : "0"(env_flag));
                cmp = sz1 < sz2;
                GTE_NCLIP();
                count--;
                if (cmp == z_mode) sz1 = sz2;
                env_flag &= cur_w0;
                cmp = sz1 < sz3;
                if (cmp == z_mode) sz1 = sz3;
                opz1 = -opz1;
                cmp = sz1 < sz4;
                if (cmp == z_mode) sz1 = sz4;
                GTE_MFC2(24, opz2);
                sz1 <<= shift;
                if (flip != 0) {
                    opz1 = -opz1;
                    opz2 = -opz2;
                }
                {
                    register int cull __asm__("$3") = opz2 & opz1;
                    if (opz1 < 0) opz1 = -opz1;
                    cull &= (int)cur_w0;
                    if (cull >= 0) {
                        register unsigned int ot_off __asm__("$2");
                        sz1 >>= 13;
                        cmp = sz1 < 4096;
                        if (opz2 < 0) opz2 = -opz2;
                        abs_area = opz1 + opz2;
                        if (!cmp) sz1 = 4095;
                        ot_off = sz1 << 2;
                        ot_e = (unsigned int *)((char *)ot + ot_off);
                        if (env_flag != 0) {
                            __asm__ volatile (
                                "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                "swc2 $4, %4\n\tswc2 $5, %5"
                                : "=m"(*(int *)&ctx->sub_verts[3].pos.vx), "=m"(*(int *)&ctx->sub_verts[3].pos.vz),
                                  "=m"(*(int *)&ctx->sub_verts[2].pos.vx), "=m"(*(int *)&ctx->sub_verts[2].pos.vz),
                                  "=m"(*(int *)&ctx->sub_verts[0].pos.vx), "=m"(*(int *)&ctx->sub_verts[0].pos.vz));
                            EMIT_ENV_QUAD(ctx, pkt, ot_e, w1, w2);
                        }
                        {
                            register unsigned int uv0 __asm__("$5") = *(unsigned int *)(poly + 16);
                            register unsigned int base __asm__("$2") = ctx->uv_clut_base;
                            register unsigned int uv23 __asm__("$4") = *(unsigned int *)(poly + 24);
                            register unsigned int uv1 __asm__("$7");
                            register int small __asm__("$2");
                            __asm__ volatile ("" : "=r"(uv0), "=r"(base), "=r"(uv23) : "0"(uv0), "1"(base), "2"(uv23));
                            uv0 += base;
                            small = abs_area < 1568;
                            uv1 = *(unsigned int *)(poly + 20);
                            __asm__ volatile ("" : "=r"(uv1) : "0"(uv1));
                            if (!small) {
                                register int depth __asm__("$15");
                                register SubVert **stk __asm__("$14");
                                register SubVert *vp __asm__("$11");
                                register SubVert *c0 __asm__("$13");
                                register SubVert *c1 __asm__("$8");
                                register SubVert *c2 __asm__("$10");
                                register SubVert *c3 __asm__("$9");
                                register int i __asm__("$7");
                                ctx->sub_max_d = 5;
                                ctx->sub_ot = ot_e;
                                ctx->sub_head = pkt;
                                ctx->sub_thresh = 2048;
                                *(unsigned short *)&ctx->sub_verts[0].u = uv0;
                                *(unsigned short *)&ctx->sub_verts[1].u = uv1;
                                *(unsigned short *)&ctx->sub_verts[2].u = uv23;
                                SWL_OFF(uv23, ctx, 355);
                                if (env_flag == 0) {
                                    __asm__ volatile (
                                        "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                        "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                        "swc2 $4, %4\n\tswc2 $5, %5"
                                        : "=m"(*(int *)&ctx->sub_verts[3].pos.vx), "=m"(*(int *)&ctx->sub_verts[3].pos.vz),
                                          "=m"(*(int *)&ctx->sub_verts[2].pos.vx), "=m"(*(int *)&ctx->sub_verts[2].pos.vz),
                                          "=m"(*(int *)&ctx->sub_verts[0].pos.vx), "=m"(*(int *)&ctx->sub_verts[0].pos.vz));
                                }
                                GTE_SWC2_V(6, ctx->sub_rgb0);
                                ctx->sub_clut_tp = uv1;
                                SWL_OFF(uv0, ctx, 165);
                                GTE_SWC2_V(12, ctx->sub_verts[2].sxy);
                                GTE_SWC2_V(13, ctx->sub_verts[0].sxy);
                                GTE_SWC2_V(14, ctx->sub_verts[3].sxy);

                                {
                                    register unsigned int mask __asm__("$5") = 0xf7ffffff;
                                    __asm__ volatile ("" : "=r"(mask) : "0"(mask));
                                    depth = 0;
                                    stk = ctx->sub_stack;
                                    vp = &ctx->sub_verts[4];
                                    {
                                        register unsigned char *hd __asm__("$4") = ctx->sub_head;
                                        register unsigned int r0 __asm__("$3") = ctx->sub_rgb0;
                                        stk[0] = &ctx->sub_verts[0];
                                        stk[1] = &ctx->sub_verts[1];
                                        stk[2] = &ctx->sub_verts[2];
                                        stk[3] = &ctx->sub_verts[3];
                                        r0 &= mask;
                                        ctx->sub_tail = hd;
                                        ctx->sub_cur = hd;
                                        ctx->sub_rgb1 = r0;
                                    }
                                }

                            quad_top:
                                {
                                    SubVert *p0 = stk[0], *p1 = stk[1], *p2 = stk[2], *p3 = stk[3];
                                    {
                                        int x1 = p1->pos.vx, x2 = p2->pos.vx, x0 = p0->pos.vx, x3 = p3->pos.vx;
                                        vp[2].pos.vx = (x1 + x2) >> 1;
                                        vp[4].pos.vx = (x3 + x0) >> 1;
                                        vp[1].pos.vx = (x0 + x1) >> 1;
                                        vp[3].pos.vx = (x2 + x3) >> 1;
                                        vp[0].pos.vx = (x0 + x1 + x2 + x3) >> 2;
                                    }
                                    {
                                        int y1 = p1->pos.vy, y2 = p2->pos.vy, y0 = p0->pos.vy, y3 = p3->pos.vy;
                                        vp[2].pos.vy = (y1 + y2) >> 1;
                                        vp[4].pos.vy = (y3 + y0) >> 1;
                                        vp[1].pos.vy = (y0 + y1) >> 1;
                                        vp[3].pos.vy = (y2 + y3) >> 1;
                                        vp[0].pos.vy = (y0 + y1 + y2 + y3) >> 2;
                                    }
                                    {
                                        int z1 = p1->pos.vz, z2 = p2->pos.vz, z0 = p0->pos.vz, z3 = p3->pos.vz;
                                        vp[2].pos.vz = (z1 + z2) >> 1;
                                        vp[4].pos.vz = (z3 + z0) >> 1;
                                        vp[1].pos.vz = (z0 + z1) >> 1;
                                        vp[3].pos.vz = (z2 + z3) >> 1;
                                        vp[0].pos.vz = (z0 + z1 + z2 + z3) >> 2;
                                    }
                                    __asm__ volatile (
                                        ".set noreorder\n\t"
                                        "lwc2 $0, 4(%0)\n\t"
                                        "lwc2 $1, 8(%0)\n\t"
                                        "lwc2 $2, 20(%0)\n\t"
                                        "lwc2 $3, 24(%0)\n\t"
                                        "lwc2 $4, 36(%0)\n\t"
                                        "lwc2 $5, 40(%0)\n\t"
                                        ".set reorder"
                                        : : "r"(vp));
                                    {
                                        int u0 = p0->u, u1 = p1->u, u2, u3;
                                        GTE_RTPT();
                                        u2 = p2->u; u3 = p3->u;
                                        vp[2].u = (u1 + u2) >> 1;
                                        __asm__ volatile ("" : : : "memory");
                                        vp[4].u = (u3 + u0) >> 1;
                                        vp[1].u = (u0 + u1) >> 1;
                                        vp[3].u = (u2 + u3) >> 1;
                                        vp[0].u = (u0 + u1 + u2 + u3) >> 2;
                                    }
                                    GTE_SWC2_V(12, vp[0].sxy);
                                    GTE_SWC2_V(13, vp[1].sxy);
                                    GTE_SWC2_V(14, vp[2].sxy);
                                    __asm__ volatile (
                                        ".set noreorder\n\t"
                                        "lwc2 $2, 52(%0)\n\t"
                                        "lwc2 $3, 56(%0)\n\t"
                                        "lwc2 $4, 68(%0)\n\t"
                                        "lwc2 $5, 72(%0)\n\t"
                                        ".set reorder"
                                        : : "r"(vp));
                                    {
                                        int v0_ = p0->v, v1_ = p1->v, v2_, v3_;
                                        GTE_RTPT();
                                        v2_ = p2->v; v3_ = p3->v;
                                        vp[2].v = (v1_ + v2_) >> 1;
                                        __asm__ volatile ("" : : : "memory");
                                        vp[4].v = (v3_ + v0_) >> 1;
                                        vp[1].v = (v0_ + v1_) >> 1;
                                        vp[3].v = (v2_ + v3_) >> 1;
                                        vp[0].v = (v0_ + v1_ + v2_ + v3_) >> 2;
                                    }
                                    GTE_SWC2_V(13, vp[3].sxy);
                                    GTE_SWC2_V(14, vp[4].sxy);
                                }

                                {
                                    register unsigned char *cp __asm__("$4");
                                    register int ft3_words __asm__("$10");
                                    register unsigned int clut __asm__("$9");
                                    register unsigned int tpage __asm__("$8");
                                    register int ei __asm__("$6");
                                    __asm__ volatile (
                                        "lw %0, 180(%2)\n\t"
                                        "addiu %1, $0, 7"
                                        : "=r"(cp), "=r"(ft3_words) : "r"(ctx));
                                    LWL_OFF(clut, ctx, 165);
                                    tpage = ctx->sub_clut_tp;
                                    __asm__ volatile ("" : "=r"(tpage) : "0"(tpage));
                                    ei = 3;
                                    do {
                                        register SubVert *vb __asm__("$3");
                                        register SubVert *va __asm__("$5");
                                        SubVert *vm = &vp[1];
                                        unsigned int uv_m;
                                        int area;
                                        vb = stk[1];
                                        va = stk[0];
                                        if (ei == 0) vb = stk[-3];
                                        GTE_LWC2(12, va->sxy);
                                        GTE_LWC2(13, vb->sxy);
                                        GTE_LWC2(14, vm->sxy);
                                        ei--;
                                        stk++;
                                        GTE_NCLIP();
                                        {
                                            unsigned int rgb1 = ctx->sub_rgb1;
                                            LWR_OFF(clut, va, 2);
                                            *(unsigned int *)(cp + 4) = rgb1;
                                        }
                                        LWR_OFF(tpage, vb, 2);
                                        *(unsigned int *)(cp + 12) = clut;
                                        LWR_NEW(uv_m, vm, 2);
                                        *(unsigned int *)(cp + 20) = tpage;
                                        *(unsigned int *)(cp + 28) = uv_m;
                                        GTE_MFC2(24, area);
                                        GTE_SWC2_V(12, *(unsigned int *)(cp + 8));
                                        GTE_SWC2(13, *(unsigned int *)(cp + 16));
                                        if (area != 0) {
                                            unsigned char *np;
                                            unsigned int nsh;
                                            GTE_SWC2_V(14, *(unsigned int *)(cp + 24));
                                            np = cp + 32;
                                            nsh = (unsigned int)np << 8;
                                            cp[3] = ft3_words;
                                            SWL_OFF(nsh, cp, 2);
                                            ctx->sub_tail = cp;
                                            cp = np;
                                        }
                                        vp++;
                                    } while (ei >= 0);
                                    ctx->sub_cur = cp;
                                    stk -= 4;
                                    vp -= 4;
                                }

                                i = 3;
                            do {
                                {
                                    register int prev __asm__("$3") = i - 1;
                                    if (i >= 0) {
                                        do {
                                        register int odd __asm__("$2") = i & 1;
                                        register unsigned char *cp __asm__("$5");
                                        unsigned int clut, tpage;
                                        register int a1 __asm__("$4");
                                        register int a2 __asm__("$2");
                                        register int thresh __asm__("$6");
                                        register int max_d __asm__("$3");
                                        register int diff __asm__("$2");
                                        __asm__ ("" : "=r"(odd) : "0"(odd));
                                        prev &= 3;
                                        if (odd == 0) {
                                            {
                                                register unsigned int o0 __asm__("$2") = (unsigned int)(i << 2);
                                                c0 = *(SubVert **)(o0 + (unsigned int)stk);
                                            }
                                            {
                                                register unsigned int o1 __asm__("$2") = (unsigned int)(i << 4) + 16;
                                                c1 = (SubVert *)((char *)vp + o1);
                                            }
                                            c2 = &vp[0];
                                            {
                                                register unsigned int o3 __asm__("$2") = (unsigned int)(prev << 4) + 16;
                                                c3 = (SubVert *)((char *)vp + o3);
                                            }
                                        } else {
                                            {
                                                register unsigned int o0 __asm__("$2") = (unsigned int)(prev << 4) + 16;
                                                c0 = (SubVert *)((char *)vp + o0);
                                            }
                                            {
                                                register unsigned int o1 __asm__("$2") = (unsigned int)(i << 2);
                                                c1 = *(SubVert **)(o1 + (unsigned int)stk);
                                            }
                                            {
                                                register unsigned int o2 __asm__("$2") = (unsigned int)(i << 4) + 16;
                                                c2 = (SubVert *)((char *)vp + o2);
                                            }
                                            c3 = &vp[0];
                                        }
                                        i--;
                                        GTE_LWC2(12, c1->sxy);
                                        GTE_LWC2(13, c0->sxy);
                                        GTE_LWC2(14, c2->sxy);
                                        cp = ctx->sub_cur;
                                        {
                                            unsigned int rgb0 = ctx->sub_rgb0;
                                            GTE_NCLIP();
                                            *(unsigned int *)(cp + 4) = rgb0;
                                        }
                                        LWL_OFF(clut, ctx, 165);
                                        tpage = ctx->sub_clut_tp;
                                        LWR_OFF(clut, c1, 2);
                                        LWR_OFF(tpage, c0, 2);
                                        *(unsigned int *)(cp + 12) = clut;
                                        *(unsigned int *)(cp + 20) = tpage;
                                        LWR_OFF(clut, c2, 2);
                                        GTE_MFC2(24, a1);
                                        GTE_LWC2(12, c3->sxy);
                                        LWR_OFF(tpage, c3, 2);
                                        *(unsigned int *)(cp + 28) = clut;
                                        {
                                            register unsigned int sxy0 __asm__("$2") = c1->sxy;
                                            GTE_NCLIP();
                                            *(unsigned int *)(cp + 36) = tpage;
                                            *(unsigned int *)(cp + 8) = sxy0;
                                        }
                                        {
                                            register int ft4_words __asm__("$2") = 9;
                                            register unsigned int nsh __asm__("$2");
                                            __asm__ volatile ("" : "=r"(ft4_words) : "0"(ft4_words));
                                            cp[3] = ft4_words;
                                            nsh = (unsigned int)(cp + 40) << 8;
                                            SWL_OFF(nsh, cp, 2);
                                        }
                                        max_d = ctx->sub_max_d;
                                        __asm__ volatile (
                                            ".set noreorder\n\t"
                                            "mfc2 %0, $24\n\t"
                                            "lw %1, 184(%2)\n\t"
                                            ".set reorder"
                                            : "=r"(a2), "=r"(thresh) : "r"(ctx));
                                        diff = a1 - a2;
                                        GTE_SWC2(13, *(unsigned int *)(cp + 16));
                                        if (diff < 0) diff = -diff;
                                        {
                                            register int lt __asm__("$2") = diff < thresh;
                                            if (!lt) {
                                                register int can_sub __asm__("$3") = depth < max_d;
                                                if (can_sub) goto quad_push;
                                            }
                                        }
                                        GTE_SWC2_V(14, *(unsigned int *)(cp + 24));
                                        GTE_SWC2_V(12, *(unsigned int *)(cp + 32));
                                        prev = i - 1;
                                        {
                                            register unsigned char *np __asm__("$2") = cp + 40;
                                            ctx->sub_tail = cp;
                                            ctx->sub_cur = np;
                                        }
                                        } while (i >= 0);
                                    }
                                }
                                depth--;
                                i = ctx->sub_idx[depth];
                                stk -= 4;
                                vp -= 5;
                            } while (depth >= 0);
                                {
                                    unsigned int hsh = (unsigned int)ctx->sub_head << 8;
                                    unsigned int *sot = ctx->sub_ot;
                                    unsigned char *tail = ctx->sub_tail;
                                    unsigned int old;
                                    LWL_OFF(old, sot, 2);
                                    SWL_OFF(hsh, sot, 2);
                                    SWL_OFF(old, tail, 2);
                                }
                                pkt = ctx->sub_cur;
                                goto quad_done;
                            quad_push:
                                {
                                    register RenderCtx *idxctx __asm__("$2") = (RenderCtx *)((char *)ctx + depth);
                                    __asm__ volatile ("" : "=r"(idxctx) : "0"(idxctx));
                                    __asm__ volatile ("addiu %0, %0, 16" : "=r"(stk) : "0"(stk));
                                    vp += 5;
                                    depth++;
                                    idxctx->sub_idx[0] = i;
                                    stk[0] = c0;
                                    stk[1] = c1;
                                    stk[2] = c2;
                                    stk[3] = c3;
                                }
                                goto quad_top;
                            quad_done:;
                            } else {
                                unsigned int quad_sxy;
                                *(unsigned int *)pkt = 0x09000000;
                                ADD_PRIM(ot_e, pkt);
                                *(unsigned int *)(pkt + 12) = uv0;
                                *(unsigned int *)(pkt + 20) = uv1;
                                *(unsigned int *)(pkt + 36) = uv23;
                                SWL_OFF(uv23, pkt, 29);
                                quad_sxy = ctx->sub_verts[1].sxy;
                                GTE_SWC2_V(12, *(unsigned int *)(pkt + 32));
                                GTE_SWC2_V(13, *(unsigned int *)(pkt + 8));
                                GTE_SWC2_V(14, *(unsigned int *)(pkt + 24));
                                *(unsigned int *)(pkt + 16) = quad_sxy;
                                GTE_SWC2_V(6, *(unsigned int *)(pkt + 4));
                                pkt += 40;
                            }
                        }
                    }
                }
                poly += 28;
            }
            model = ctx->model;
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    /* Loop 7: GT3 */
    {
        register int count __asm__("$15") = model->num_gt3;
        register unsigned char *poly __asm__("$10") = ctx->poly_ptr;
        if (count != 0) {
            register unsigned int w0 __asm__("$14") = *(unsigned int *)poly;
            register unsigned char *pkt __asm__("$7") = ctx->pkt;
            register SVECTOR *verts __asm__("$16") = ctx->verts;
            register unsigned int *ot __asm__("$22") = ctx->ot;
            register int shift __asm__("$21") = ctx->pos_shift;
            register int flip __asm__("$20") = ctx->flip_cull;
            register unsigned int env_mask __asm__("$19") = ctx->env_mask;
            register SVECTOR *v0 __asm__("$25");
            register SVECTOR *v1 __asm__("$18");
            register SVECTOR *v2 __asm__("$17");
            UNPACK_V0(v0, verts, w0);
            UNPACK_V1(v1, verts, w0);
            UNPACK_V2(v2, verts, w0);
            __asm__ ("" : "=r"(count) : "0"(count));
            while (count != 0) {
                register unsigned int cur_w0 __asm__("$9");
                register unsigned int w1 __asm__("$11");
                register unsigned int w2 __asm__("$24");
                register int z_mode __asm__("$13");
                register int opz __asm__("$4");
                register int sz1 __asm__("$2");
                register int sz2 __asm__("$6");
                register int sz3 __asm__("$8");
                register int cmp __asm__("$3");
                register int cull __asm__("$5");
                register unsigned int *ot_e __asm__("$8");
                GTE_LOAD_V012(v2, v1, v0);
                count--;
                cur_w0 = w0;
                GTE_RTPT();
                w0 = *(unsigned int *)(poly + 36);
                w1 = *(unsigned int *)(poly + 4);
                w2 = *(unsigned int *)(poly + 8);
                UNPACK_V0(v0, verts, w0);
                UNPACK_V1(v1, verts, w0);
                z_mode = w1 >> 31;
                GTE_NCLIP();
                UNPACK_V2(v2, verts, w0);
                GTE_LOAD_RGB_AND_OPZ(*(unsigned int *)(poly + 12), opz);
                GTE_MFC2(17, sz1);
                GTE_MFC2(18, sz2);
                GTE_MFC2(19, sz3);
                if (flip != 0) opz = -opz;
                cmp = sz1 < sz2;
                cull = opz & (int)cur_w0;
                if (cmp == z_mode) sz1 = sz2;
                if (cull >= 0) {
                    register unsigned int env_flag __asm__("$5") = cur_w0 & env_mask;
                    cmp = sz1 < sz3;
                    if (cmp == z_mode) sz1 = sz3;
                    sz1 = (sz1 << shift) >> 13;
                    if (sz1 >= 4096) sz1 = 4095;
                    ot_e = &ot[sz1];
                    if (env_flag != 0) {
                        EMIT_ENV_TRI(ctx, pkt, ot_e, w1, w2, 0x07000000);
                    }
                    GTE_LWC2(20, *(unsigned int *)(poly + 28));
                    GTE_LWC2(21, *(unsigned int *)(poly + 32));
                    {
                        unsigned int uv0 = *(unsigned int *)(poly + 16);
                        unsigned int base = ctx->uv_clut_base;
                        unsigned int uv1 = *(unsigned int *)(poly + 20);
                        unsigned int uv2 = *(unsigned int *)(poly + 24);
                        *(unsigned int *)pkt = 0x09000000;
                        {
                            unsigned int _sh = (unsigned int)pkt << 8;
                            unsigned int ot_next;
                            uv0 += base;
                            __asm__ volatile ("lwl %0, 2(%1)" : "=r"(ot_next) : "r"(ot_e));
                            __asm__ volatile ("swl %0, 2(%1)" : : "r"(_sh), "r"(ot_e) : "memory");
                            __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_next), "r"(pkt) : "memory");
                        }
                        *(unsigned int *)(pkt + 12) = uv0;
                        *(unsigned int *)(pkt + 24) = uv1;
                        *(unsigned int *)(pkt + 36) = uv2;
                        GTE_SWC2_V(12, *(unsigned int *)(pkt + 32));
                        GTE_SWC2_V(13, *(unsigned int *)(pkt + 20));
                        GTE_SWC2_V(14, *(unsigned int *)(pkt + 8));
                        GTE_SWC2_V(6, *(unsigned int *)(pkt + 4));
                        GTE_SWC2_V(20, *(unsigned int *)(pkt + 16));
                        GTE_SWC2_V(21, *(unsigned int *)(pkt + 28));
                    }
                    pkt += 40;
                }
                poly += 36;
            }
            model = ctx->model;
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }

    /* Loop 8: GT4 */
    {
        register int count __asm__("$17") = model->num_gt4;
        register unsigned char *poly __asm__("$9") = ctx->poly_ptr;
        if (count != 0) {
            register unsigned int w0 __asm__("$24") = *(unsigned int *)poly;
            register unsigned char *pkt __asm__("$7") = ctx->pkt;
            register SVECTOR *verts __asm__("$3") = ctx->verts;
            register int flip __asm__("$21") = ctx->flip_cull;
            register SVECTOR *v0 __asm__("$20");
            register SVECTOR *v1 __asm__("$19");
            register SVECTOR *v2 __asm__("$18");
            UNPACK_V0(v0, verts, w0);
            UNPACK_V1(v1, verts, w0);
            UNPACK_V2(v2, verts, w0);
            __asm__ ("" : "=r"(count) : "0"(count));
            while (count != 0) {
                register unsigned int cur_w0 __asm__("$15");
                register unsigned int w1 __asm__("$13");
                register unsigned int w2 __asm__("$25");
                register unsigned int v3_0 __asm__("$4");
                register unsigned int v3_1 __asm__("$5");
                register int opz1 __asm__("$5");
                register int opz2 __asm__("$3");
                register int sz1 __asm__("$4");
                register int sz2 __asm__("$10");
                register int sz3 __asm__("$11");
                register int sz4 __asm__("$8");
                register int z_mode __asm__("$3");
                register int shift __asm__("$14");
                register int cmp __asm__("$2");
                register unsigned int *ot __asm__("$16");
                register unsigned int *ot_e __asm__("$8");
                register unsigned int env_flag __asm__("$6");
                SVECTOR *v3;
                GTE_LOAD_V012(v1, v2, v0);
                verts = ctx->verts;
                __asm__ volatile ("" : "=r"(verts) : "0"(verts));
                cur_w0 = w0;
                GTE_RTPT();
                w1 = *(unsigned int *)(poly + 4);
                w0 = *(unsigned int *)(poly + 40);
                v3 = &verts[w1 & 0x1ff];
                v3_0 = *(unsigned int *)v3;
                v3_1 = *((unsigned int *)v3 + 1);
                GTE_NCLIP();
                UNPACK_V0(v0, verts, w0);
                UNPACK_V1(v1, verts, w0);
                __asm__ volatile (
                    ".set noreorder\n\t"
                    "mtc2 %1, $0\n\t"
                    "mtc2 %2, $1\n\t"
                    "mfc2 %0, $24\n\t"
                    ".set reorder"
                    : "=r"(opz1) : "r"(v3_0), "r"(v3_1));
                GTE_SWC2_V(12, ctx->sub_verts[1].sxy);
                GTE_MFC2(17, sz1);
                GTE_MFC2(18, sz2);
                GTE_MFC2(19, sz3);
                ot = ctx->ot;
                shift = ctx->pos_shift;
                GTE_RTPS();
                w2 = *(unsigned int *)(poly + 8);
                __asm__ volatile ("" : "=r"(w2) : "0"(w2));
                UNPACK_V2(v2, verts, w0);
                GTE_LWC2(6, *(unsigned int *)(poly + 12));
                z_mode = w1 >> 31;
                GTE_MFC2(19, sz4);
                env_flag = ctx->env_mask;
                __asm__ volatile ("" : "=r"(env_flag) : "0"(env_flag));
                cmp = sz1 < sz2;
                GTE_NCLIP();
                count--;
                if (cmp == z_mode) sz1 = sz2;
                env_flag &= cur_w0;
                cmp = sz1 < sz3;
                if (cmp == z_mode) sz1 = sz3;
                opz1 = -opz1;
                cmp = sz1 < sz4;
                if (cmp == z_mode) sz1 = sz4;
                GTE_MFC2(24, opz2);
                sz1 <<= shift;
                if (flip != 0) {
                    opz1 = -opz1;
                    opz2 = -opz2;
                }
                {
                    register int cull __asm__("$2") = (opz2 & opz1) & (int)cur_w0;
                    if (cull >= 0) {
                        register unsigned int ot_off __asm__("$2");
                        sz1 >>= 13;
                        if (sz1 >= 4096) sz1 = 4095;
                        ot_off = sz1 << 2;
                        ot_e = (unsigned int *)((char *)ot + ot_off);
                        if (env_flag != 0) {
                            EMIT_ENV_QUAD(ctx, pkt, ot_e, w1, w2);
                        }
                        GTE_LWC2(20, *(unsigned int *)(poly + 28));
                        GTE_LWC2(21, *(unsigned int *)(poly + 32));
                        GTE_LWC2(22, *(unsigned int *)(poly + 36));
                        {
                            unsigned int uv0 = *(unsigned int *)(poly + 16);
                            unsigned int base = ctx->uv_clut_base;
                            unsigned int uv1 = *(unsigned int *)(poly + 20);
                            unsigned int uv23 = *(unsigned int *)(poly + 24);
                            unsigned int quad_sxy;
                            *(unsigned int *)pkt = 0x0c000000;
                            {
                                unsigned int _sh = (unsigned int)pkt << 8;
                                unsigned int ot_next;
                                uv0 += base;
                                __asm__ volatile ("lwl %0, 2(%1)" : "=r"(ot_next) : "r"(ot_e));
                                __asm__ volatile ("swl %0, 2(%1)" : : "r"(_sh), "r"(ot_e) : "memory");
                                __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_next), "r"(pkt) : "memory");
                            }
                            *(unsigned int *)(pkt + 12) = uv0;
                            *(unsigned int *)(pkt + 24) = uv1;
                            *(unsigned int *)(pkt + 48) = uv23;
                            SWL_OFF(uv23, pkt, 37);
                            quad_sxy = ctx->sub_verts[1].sxy;
                            GTE_SWC2_V(12, *(unsigned int *)(pkt + 44));
                            GTE_SWC2_V(13, *(unsigned int *)(pkt + 8));
                            GTE_SWC2_V(14, *(unsigned int *)(pkt + 32));
                            *(unsigned int *)(pkt + 20) = quad_sxy;
                            GTE_SWC2_V(6, *(unsigned int *)(pkt + 4));
                            GTE_SWC2_V(20, *(unsigned int *)(pkt + 16));
                            GTE_SWC2_V(21, *(unsigned int *)(pkt + 40));
                            GTE_SWC2_V(22, *(unsigned int *)(pkt + 28));
                        }
                        pkt += 52;
                    }
                }
                poly += 40;
            }
            ctx->poly_ptr = poly;
            ctx->pkt = pkt;
        }
    }
}
