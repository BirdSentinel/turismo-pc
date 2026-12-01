#include <sys/types.h>
#include <libgte.h>
#include "gt_render.h"
#include "gt_mesh_render.h"

void setup_course_block_matrix();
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
    short flags;        /* 0 */
    unsigned char u, v; /* 2, 3 */
    SVECTOR pos;        /* 4..11 */
    unsigned int sxy;   /* 12..15 */
} SubVert;

typedef struct {
    short camera_ptr_lo;
    short camera_ptr_hi;
    short scr_w;              /* 4 */
    short scr_h;              /* 6 */
    unsigned short near_z;    /* 8 */
    short pad0a[15];
    unsigned short pos_shift; /* 40 */
    short mat_shift;          /* 42 */
    int pad2c[28];            /* 44..155 */
    unsigned int clip_rgb;    /* 156 */
    unsigned int subdiv_rgb;  /* 160 */
    unsigned int clip_tex;    /* 164 (clut at 164..165, tpage at 166..167) */
    void *clip_ot;            /* 168 */
    void *clip_pkt;           /* 172 */
    void *subdiv_last;        /* 176 */
    void *clip_pkt_out;       /* 180 */
    int subdiv_thresh;        /* 184 */
    unsigned short subdiv_max_depth; /* 188 */
    short padbe[3];           /* 190..195 */
    signed char subdiv_idx[8];/* 196..203 */
    SubVert *subdiv_stk[25];  /* 204..303 */
    SubVert subdiv_v[38];     /* 304..911 */
    int after_subdiv_padding[4];            /* 912..927 */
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

void draw_course_block(CarRenderCtx *ctx, void *obj, int lod)
{
    CarMesh *mesh;
    register unsigned char *poly __asm__("$2");
    void *next_poly;

    mesh = (CarMesh *)((unsigned char *)obj + 164);
    if (lod != 0) {
        mesh = *(CarMesh **)((unsigned char *)obj + 148);
    }
    ctx->obj = obj;
    ctx->verts = (unsigned char *)mesh->verts;
    setup_course_block_matrix(ctx);
    poly = (unsigned char *)mesh->polys;
    __asm__ volatile ("" : "=r"(poly) : "0"(poly));
    ctx->poly_ptr = poly;

    /* 1. POLY_F3 */
    {
        register int count __asm__("$13");
        register unsigned char *p __asm__("$11");
        count = mesh->n_f3;
        p = poly;
        ctx->mesh = mesh;
        if (count != 0) {
            register unsigned int hdr __asm__("$9");
            register unsigned int *pkt __asm__("$7");
            register unsigned char *verts __asm__("$12");
            register unsigned int *ot __asm__("$20");
            register int shift __asm__("$19");
            register unsigned short *flut __asm__("$18");
            register unsigned char *v0 __asm__("$17");
            register unsigned char *v1 __asm__("$15");
            register unsigned char *v2 __asm__("$14");
            hdr = *(unsigned int *)p;
            pkt = ctx->pkt;
            verts = ctx->verts;
            ot = ctx->ot;
            shift = ctx->pos_shift;
            flut = ctx->fog_lut;
            { register unsigned int _i __asm__("$2"); _i = (hdr & 0x1ff) << 3; v0 = verts + _i; }
            { register unsigned int _i __asm__("$2"); _i = (hdr >> 6) & 0xff8; v1 = verts + _i; }
            { register unsigned int _i __asm__("$2"); _i = (hdr >> 15) & 0xff8; v2 = verts + _i; }
            __asm__ ("" : "=r"(count) : "0"(count));
            if (count != 0) {
                register unsigned int tag __asm__("$21");
                tag = 0x04000000;
                __asm__ volatile ("" : "=r"(tag) : "0"(tag));
                do {
                    register unsigned int cur_hdr __asm__("$10");
                    register unsigned int w1 __asm__("$3");
                    register int z0 __asm__("$4");
                    register int z1 __asm__("$5");
                    register int z2 __asm__("$8");
                    register unsigned int nofog __asm__("$6");
                    register int bias __asm__("$3");
                    register int opz __asm__("$5");
                    register int cull __asm__("$2");
                    GTE_LOAD_V012(v1, v0, v2);
                    count--;
                    cur_hdr = hdr;
                    GTE_RTPT();
                    hdr = *(unsigned int *)(p + 12);
                    w1 = *(unsigned int *)(p + 4);
                    { register unsigned int _i __asm__("$2"); _i = (hdr & 0x1ff) << 3; v0 = verts + _i; }
                    { register unsigned int _i __asm__("$2"); _i = (hdr >> 6) & 0xff8; v1 = verts + _i; }
                    { register unsigned int _i __asm__("$2"); _i = (hdr >> 15) & 0xff8; v2 = verts + _i; }
                    GTE_MFC2(17, z0);
                    GTE_MFC2(18, z1);
                    GTE_MFC2(19, z2);
                    nofog = w1 & 0x08000000;
                    GTE_NCLIP();
                    {
                        register int _c __asm__("$2");
                        _c = z0 < z1;
                        bias = (cur_hdr >> 23);
                        if (_c) z0 = z1;
                        _c = z0 < z2;
                        bias &= 0x30;
                        if (_c) z0 = z2;
                    }
                    z0 >>= shift;
                    GTE_MFC2(24, opz);
                    {
                        register int _lt __asm__("$2");
                        _lt = z0 < 4096;
                        if (!_lt) z0 = 4095;
                    }
                    cull = opz & (int)cur_hdr;
                    bias += z0;
                    if (cull >= 0) {
                        register int fog __asm__("$2");
                        register unsigned int *ot_e __asm__("$2");
                        fog = 0;
                        if (nofog == 0) {
                            register unsigned int _fi __asm__("$2");
                            _fi = z0 << 1;
                            fog = *(unsigned short *)(_fi + (unsigned int)flut);
                        }
                        __asm__ volatile (
                            ".set noreorder\n\t"
                            "lwc2 $6, 8(%0)\n\t"
                            "mtc2 %1, $8\n\t"
                            ".set reorder"
                            : : "r"(p), "r"(fog));
                        {
                            register unsigned int _o __asm__("$2");
                            _o = bias << 2;
                            ot_e = (unsigned int *)((unsigned char *)ot + _o);
                        }
                        __asm__ volatile ("nop; nop; c2 0x780010");
                        pkt[0] = tag;
                        ADD_PRIM(ot_e, pkt);
                        GTE_SWC2_V(22, pkt[1]);
                        GTE_SWC2_V(12, pkt[3]);
                        GTE_SWC2_V(13, pkt[2]);
                        GTE_SWC2_V(14, pkt[4]);
                        pkt += 5;
                    }
                    p += 12;
                } while (count != 0);
            }
            mesh = ctx->mesh;
            ctx->pkt = pkt;
            ctx->poly_ptr = p;
        }
    }

    /* 2. POLY_F4 */
    {
        register int count __asm__("$15");
        register unsigned char *p __asm__("$14");
        count = mesh->n_f4;
        p = ctx->poly_ptr;
        ctx->mesh = mesh;
        if (count != 0) {
            register unsigned int hdr __asm__("$10");
            register unsigned int *pkt __asm__("$8");
            register unsigned char *verts __asm__("$13");
            register unsigned int *ot __asm__("$20");
            register int shift __asm__("$19");
            register unsigned short *flut __asm__("$18");
            register unsigned char *v0 __asm__("$24");
            register unsigned char *v1 __asm__("$17");
            register unsigned char *v2 __asm__("$7");
            hdr = *(unsigned int *)p;
            pkt = ctx->pkt;
            verts = ctx->verts;
            ot = ctx->ot;
            shift = ctx->pos_shift;
            flut = ctx->fog_lut;
            { register unsigned int _i __asm__("$2"); _i = (hdr & 0x1ff) << 3; v0 = verts + _i; }
            { register unsigned int _i __asm__("$2"); _i = (hdr >> 6) & 0xff8; v1 = verts + _i; }
            { register unsigned int _i __asm__("$2"); _i = (hdr >> 15) & 0xff8; v2 = verts + _i; }
            __asm__ ("" : "=r"(count) : "0"(count));
            if (count != 0) {
                register unsigned int tag __asm__("$21");
                tag = 0x05000000;
                __asm__ volatile ("" : "=r"(tag) : "0"(tag));
                do {
                    register unsigned int cur_hdr __asm__("$11");
                    register unsigned int w1 __asm__("$12");
                    register unsigned int v3_0 __asm__("$3");
                    register unsigned int v3_1 __asm__("$4");
                    register int opz1 __asm__("$5");
                    register int z0 __asm__("$3");
                    register int z1 __asm__("$4");
                    register int z2 __asm__("$7");
                    register int z3 __asm__("$4");
                    register unsigned int nofog __asm__("$9");
                    register int bias __asm__("$6");
                    register int opz2 __asm__("$2");
                    GTE_LOAD_V012(v1, v2, v0);
                    count--;
                    cur_hdr = hdr;
                    GTE_RTPT();
                    w1 = *(unsigned int *)(p + 4);
                    hdr = *(unsigned int *)(p + 12);
                    {
                        register unsigned int *v3 __asm__("$2");
                        v3 = (unsigned int *)(verts + ((w1 & 0x1ff) << 3));
                        v3_0 = v3[0];
                        v3_1 = v3[1];
                    }
                    GTE_NCLIP();
                    { register unsigned int _i __asm__("$2"); _i = (hdr & 0x1ff) << 3; v0 = verts + _i; }
                    { register unsigned int _i __asm__("$2"); _i = (hdr >> 6) & 0xff8; v1 = verts + _i; }
                    __asm__ volatile (
                        ".set noreorder\n\t"
                        "mtc2 %1, $0\n\t"
                        "mtc2 %2, $1\n\t"
                        "mfc2 %0, $24\n\t"
                        ".set reorder"
                        : "=r"(opz1) : "r"(v3_0), "r"(v3_1));
                    GTE_SWC2_V(12, pkt[3]);
                    GTE_MFC2(17, z0);
                    GTE_MFC2(18, z1);
                    GTE_MFC2(19, z2);
                    opz1 = -opz1;
                    nofog = 0x08000000;
                    __asm__ volatile ("" : "=r"(nofog) : "0"(nofog));
                    GTE_RTPS();
                    {
                        register int _c __asm__("$2");
                        _c = z0 < z1;
                        bias = (cur_hdr >> 23);
                        if (_c) z0 = z1;
                        _c = z0 < z2;
                        bias &= 0x30;
                        if (_c) z0 = z2;
                    }
                    { register unsigned int _i __asm__("$2"); _i = (hdr >> 15) & 0xff8; v2 = verts + _i; }
                    __asm__ volatile (
                        ".set noreorder\n\t"
                        "lwc2 $6, 8(%1)\n\t"
                        "mfc2 %0, $19\n\t"
                        ".set reorder"
                        : "=r"(z3) : "r"(p));
                    opz1 = (int)cur_hdr & opz1;
                    __asm__ volatile ("" : "=r"(opz1) : "0"(opz1));
                    {
                        register int _c __asm__("$2");
                        _c = z0 < z3;
                        GTE_NCLIP();
                        if (_c) z0 = z3;
                        z0 >>= shift;
                    }
                    {
                        register int _lt __asm__("$2");
                        _lt = z0 < 4096;
                        nofog &= w1;
                        if (!_lt) z0 = 4095;
                    }
                    {
                        register int fog __asm__("$4");
                        fog = 0;
                        if (nofog == 0) {
                            register unsigned int _fi __asm__("$2");
                            _fi = z0 << 1;
                            fog = *(unsigned short *)(_fi + (unsigned int)flut);
                        }
                        GTE_MFC2(24, opz2);
                        __asm__ volatile ("mtc2 %0, $8" : : "r"(fog));
                    }
                    opz1 &= opz2;
                    bias += z0;
                    __asm__ volatile ("nop; nop; c2 0x780010");
                    if (opz1 >= 0) {
                        register unsigned int *ot_e __asm__("$2");
                        {
                            register unsigned int _o __asm__("$2");
                            _o = bias << 2;
                            pkt[0] = tag;
                            ot_e = (unsigned int *)((unsigned char *)ot + _o);
                        }
                        GTE_SWC2_V(12, pkt[5]);
                        GTE_SWC2_V(13, pkt[2]);
                        GTE_SWC2_V(14, pkt[4]);
                        ADD_PRIM(ot_e, pkt);
                        GTE_SWC2_V(22, pkt[1]);
                        pkt += 6;
                    }
                    p += 12;
                } while (count != 0);
            }
            mesh = ctx->mesh;
            ctx->pkt = pkt;
            ctx->poly_ptr = p;
        }
    }

    /* 3. POLY_G3 */
    {
        register int count __asm__("$13");
        register unsigned char *p __asm__("$11");
        count = mesh->n_g3;
        p = ctx->poly_ptr;
        ctx->mesh = mesh;
        if (count != 0) {
            register unsigned int hdr __asm__("$10");
            register unsigned int *pkt __asm__("$8");
            register unsigned char *verts __asm__("$14");
            register unsigned int *ot __asm__("$20");
            register int shift __asm__("$19");
            register unsigned short *flut __asm__("$18");
            register unsigned char *v0 __asm__("$24");
            register unsigned char *v1 __asm__("$17");
            register unsigned char *v2 __asm__("$15");
            hdr = *(unsigned int *)p;
            pkt = ctx->pkt;
            verts = ctx->verts;
            ot = ctx->ot;
            shift = ctx->pos_shift;
            flut = ctx->fog_lut;
            { register unsigned int _i __asm__("$2"); _i = (hdr & 0x1ff) << 3; v0 = verts + _i; }
            { register unsigned int _i __asm__("$2"); _i = (hdr >> 6) & 0xff8; v1 = verts + _i; }
            { register unsigned int _i __asm__("$2"); _i = (hdr >> 15) & 0xff8; v2 = verts + _i; }
            __asm__ ("" : "=r"(count) : "0"(count));
            if (count != 0) {
                register unsigned int tag __asm__("$21");
                tag = 0x06000000;
                __asm__ volatile ("" : "=r"(tag) : "0"(tag));
                do {
                    register unsigned int cur_hdr __asm__("$12");
                    register unsigned int w1 __asm__("$3");
                    register int z0 __asm__("$4");
                    register int z1 __asm__("$7");
                    register int z2 __asm__("$9");
                    register unsigned int nofog __asm__("$5");
                    register int bias __asm__("$6");
                    register int opz __asm__("$3");
                    register int cull __asm__("$2");
                    GTE_LOAD_V012(v1, v0, v2);
                    count--;
                    cur_hdr = hdr;
                    GTE_RTPT();
                    hdr = *(unsigned int *)(p + 20);
                    w1 = *(unsigned int *)(p + 4);
                    { register unsigned int _i __asm__("$2"); _i = (hdr & 0x1ff) << 3; v0 = verts + _i; }
                    { register unsigned int _i __asm__("$2"); _i = (hdr >> 6) & 0xff8; v1 = verts + _i; }
                    { register unsigned int _i __asm__("$2"); _i = (hdr >> 15) & 0xff8; v2 = verts + _i; }
                    GTE_MFC2(17, z0);
                    GTE_MFC2(18, z1);
                    GTE_MFC2(19, z2);
                    nofog = w1 & 0x08000000;
                    GTE_NCLIP();
                    {
                        register int _c __asm__("$2");
                        _c = z0 < z1;
                        bias = (cur_hdr >> 23);
                        if (_c) z0 = z1;
                        _c = z0 < z2;
                        bias &= 0x30;
                        if (_c) z0 = z2;
                    }
                    z0 >>= shift;
                    GTE_MFC2(24, opz);
                    {
                        register int _lt __asm__("$2");
                        _lt = z0 < 4096;
                        if (!_lt) z0 = 4095;
                    }
                    cull = opz & (int)cur_hdr;
                    bias += z0;
                    if (cull >= 0) {
                        register int fog __asm__("$3");
                        register unsigned int c0 __asm__("$2");
                        register unsigned int *ot_e __asm__("$2");
                        fog = 0;
                        if (nofog == 0) {
                            register unsigned int _fi __asm__("$2");
                            _fi = z0 << 1;
                            fog = *(unsigned short *)(_fi + (unsigned int)flut);
                        }
                        c0 = *(unsigned int *)(p + 8);
                        __asm__ volatile (
                            ".set noreorder\n\t"
                            "lwc2 $21, 12(%0)\n\t"
                            "lwc2 $22, 16(%0)\n\t"
                            "mtc2 %1, $6\n\t"
                            "mtc2 %1, $20\n\t"
                            "mtc2 %2, $8\n\t"
                            ".set reorder"
                            : : "r"(p), "r"(c0), "r"(fog));
                        {
                            register unsigned int _o __asm__("$2");
                            _o = bias << 2;
                            ot_e = (unsigned int *)((unsigned char *)ot + _o);
                        }
                        __asm__ volatile ("nop; nop; c2 0xf8002a");
                        {
                            register unsigned int _sh __asm__("$3");
                            register unsigned int ot_next __asm__("$4");
                            _sh = (unsigned int)pkt << 8;
                            __asm__ volatile ("" : "=r"(_sh) : "0"(_sh));
                            pkt[0] = tag;
                            __asm__ volatile ("lwl %0, 2(%1)" : "=r"(ot_next) : "r"(ot_e));
                            __asm__ volatile ("swl %0, 2(%1)" : : "r"(_sh), "r"(ot_e) : "memory");
                            __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_next), "r"(pkt) : "memory");
                        }
                        GTE_SWC2_V(20, pkt[1]);
                        GTE_SWC2_V(21, pkt[3]);
                        GTE_SWC2_V(22, pkt[5]);
                        GTE_SWC2_V(12, pkt[4]);
                        GTE_SWC2_V(13, pkt[2]);
                        GTE_SWC2_V(14, pkt[6]);
                        pkt += 7;
                    }
                    p += 20;
                } while (count != 0);
            }
            mesh = ctx->mesh;
            ctx->pkt = pkt;
            ctx->poly_ptr = p;
        }
    }

    /* 4. POLY_G4 */
    {
        register int count __asm__("$15");
        register unsigned char *p __asm__("$10");
        count = mesh->n_g4;
        p = ctx->poly_ptr;
        ctx->mesh = mesh;
        if (count != 0) {
            register unsigned int hdr __asm__("$11");
            register unsigned int *pkt __asm__("$7");
            register unsigned char *verts __asm__("$14");
            register unsigned int *ot __asm__("$20");
            register int shift __asm__("$19");
            register unsigned short *flut __asm__("$18");
            register unsigned char *v0 __asm__("$24");
            register unsigned char *v1 __asm__("$17");
            register unsigned char *v2 __asm__("$8");
            hdr = *(unsigned int *)p;
            pkt = ctx->pkt;
            verts = ctx->verts;
            ot = ctx->ot;
            shift = ctx->pos_shift;
            flut = ctx->fog_lut;
            { register unsigned int _i __asm__("$2"); _i = (hdr & 0x1ff) << 3; v0 = verts + _i; }
            { register unsigned int _i __asm__("$2"); _i = (hdr >> 6) & 0xff8; v1 = verts + _i; }
            { register unsigned int _i __asm__("$2"); _i = (hdr >> 15) & 0xff8; v2 = verts + _i; }
            __asm__ ("" : "=r"(count) : "0"(count));
            if (count != 0) {
                register unsigned int tag __asm__("$21");
                tag = 0x08000000;
                __asm__ volatile ("" : "=r"(tag) : "0"(tag));
                do {
                    register unsigned int cur_hdr __asm__("$12");
                    register unsigned int w1 __asm__("$13");
                    register unsigned int v3_0 __asm__("$3");
                    register unsigned int v3_1 __asm__("$4");
                    register int opz1 __asm__("$6");
                    register int z0 __asm__("$3");
                    register int z1 __asm__("$4");
                    register int z2 __asm__("$8");
                    register int z3 __asm__("$4");
                    register unsigned int nofog __asm__("$9");
                    register int bias __asm__("$5");
                    register int opz2 __asm__("$2");
                    GTE_LOAD_V012(v1, v2, v0);
                    count--;
                    cur_hdr = hdr;
                    GTE_RTPT();
                    w1 = *(unsigned int *)(p + 4);
                    hdr = *(unsigned int *)(p + 24);
                    {
                        register unsigned int *v3 __asm__("$2");
                        v3 = (unsigned int *)(verts + ((w1 & 0x1ff) << 3));
                        v3_0 = v3[0];
                        v3_1 = v3[1];
                    }
                    GTE_NCLIP();
                    { register unsigned int _i __asm__("$2"); _i = (hdr & 0x1ff) << 3; v0 = verts + _i; }
                    { register unsigned int _i __asm__("$2"); _i = (hdr >> 6) & 0xff8; v1 = verts + _i; }
                    __asm__ volatile (
                        ".set noreorder\n\t"
                        "mtc2 %1, $0\n\t"
                        "mtc2 %2, $1\n\t"
                        "mfc2 %0, $24\n\t"
                        ".set reorder"
                        : "=r"(opz1) : "r"(v3_0), "r"(v3_1));
                    GTE_SWC2_V(12, pkt[4]);
                    GTE_MFC2(17, z0);
                    GTE_MFC2(18, z1);
                    GTE_MFC2(19, z2);
                    opz1 = -opz1;
                    nofog = 0x08000000;
                    __asm__ volatile ("" : "=r"(nofog) : "0"(nofog));
                    GTE_RTPS();
                    {
                        register int _c __asm__("$2");
                        _c = z0 < z1;
                        bias = (cur_hdr >> 23);
                        if (_c) z0 = z1;
                        _c = z0 < z2;
                        bias &= 0x30;
                        if (_c) z0 = z2;
                    }
                    { register unsigned int _i __asm__("$2"); _i = (hdr >> 15) & 0xff8; v2 = verts + _i; }
                    __asm__ volatile (
                        ".set noreorder\n\t"
                        "lwc2 $6, 8(%1)\n\t"
                        "mfc2 %0, $19\n\t"
                        ".set reorder"
                        : "=r"(z3) : "r"(p));
                    opz1 = (int)cur_hdr & opz1;
                    __asm__ volatile ("" : "=r"(opz1) : "0"(opz1));
                    {
                        register int _c __asm__("$2");
                        _c = z0 < z3;
                        GTE_NCLIP();
                        if (_c) z0 = z3;
                        z0 >>= shift;
                    }
                    {
                        register int _lt __asm__("$2");
                        _lt = z0 < 4096;
                        nofog &= w1;
                        if (!_lt) z0 = 4095;
                    }
                    {
                        register int fog __asm__("$4");
                        fog = 0;
                        if (nofog == 0) {
                            register unsigned int _fi __asm__("$2");
                            _fi = z0 << 1;
                            fog = *(unsigned short *)(_fi + (unsigned int)flut);
                        }
                        GTE_MFC2(24, opz2);
                        __asm__ volatile ("mtc2 %0, $8" : : "r"(fog));
                    }
                    opz1 &= opz2;
                    bias += z0;
                    __asm__ volatile ("nop; nop; c2 0x780010");
                    if (opz1 >= 0) {
                        register unsigned int *ot_e __asm__("$5");
                        register unsigned int c1 __asm__("$2");
                        register unsigned int c2 __asm__("$3");
                        register unsigned int c3 __asm__("$4");
                        {
                            register unsigned int _o __asm__("$5");
                            _o = bias << 2;
                            ot_e = (unsigned int *)((unsigned char *)ot + _o);
                        }
                        c1 = *(unsigned int *)(p + 12);
                        c2 = *(unsigned int *)(p + 16);
                        c3 = *(unsigned int *)(p + 20);
                        GTE_SWC2_V(22, pkt[1]);
                        __asm__ volatile (
                            ".set noreorder\n\t"
                            "mtc2 %0, $20\n\t"
                            "mtc2 %1, $21\n\t"
                            "mtc2 %2, $22\n\t"
                            ".set reorder"
                            : : "r"(c1), "r"(c2), "r"(c3));
                        __asm__ volatile ("nop; nop; c2 0xf8002a");
                        pkt[0] = tag;
                        GTE_SWC2_V(12, pkt[8]);
                        GTE_SWC2_V(13, pkt[2]);
                        GTE_SWC2_V(14, pkt[6]);
                        ADD_PRIM(ot_e, pkt);
                        GTE_SWC2_V(20, pkt[3]);
                        GTE_SWC2_V(21, pkt[7]);
                        GTE_SWC2_V(22, pkt[5]);
                        pkt += 9;
                    }
                    p += 24;
                } while (count != 0);
            }
            mesh = ctx->mesh;
            ctx->pkt = pkt;
            ctx->poly_ptr = p;
        }
    }

    /* 5. POLY_FT3 */
    {
        register int count __asm__("$14");
        register unsigned char *p __asm__("$11");
        count = mesh->n_ft3;
        p = ctx->poly_ptr;
        ctx->mesh = mesh;
        if (count != 0) {
            register unsigned int *pkt __asm__("$7");
            register unsigned char *verts __asm__("$17");
            register unsigned int *ot __asm__("$20");
            register int shift __asm__("$19");
            register unsigned short *flut __asm__("$18");
            register unsigned int hdr __asm__("$24");
            register unsigned char *tex_tab __asm__("$25");
            register unsigned char *v0 __asm__("$15");
            register unsigned char *v1 __asm__("$13");
            register unsigned char *v2 __asm__("$12");
            pkt = ctx->pkt;
            verts = ctx->verts;
            ot = ctx->ot;
            shift = ctx->pos_shift;
            flut = ctx->fog_lut;
            hdr = *(unsigned int *)p;
            tex_tab = ctx->tex_table;
            { register unsigned int _i __asm__("$2"); _i = (hdr & 0x1ff) << 3; v0 = verts + _i; }
            { register unsigned int _i __asm__("$2"); _i = (hdr >> 6) & 0xff8; v1 = verts + _i; }
            { register unsigned int _i __asm__("$2"); _i = (hdr >> 15) & 0xff8; v2 = verts + _i; }
            __asm__ ("" : "=r"(count) : "0"(count));
            if (count != 0) {
                do {
                    register unsigned int cur_hdr __asm__("$9");
                    register unsigned int w1 __asm__("$3");
                    register unsigned char *te __asm__("$10");
                    register int z0 __asm__("$4");
                    register int z1 __asm__("$5");
                    register int z2 __asm__("$8");
                    register unsigned int nofog __asm__("$6");
                    register int bias __asm__("$3");
                    register int opz __asm__("$5");
                    register int cull __asm__("$2");
                    GTE_LOAD_V012(v1, v0, v2);
                    count--;
                    cur_hdr = hdr;
                    GTE_RTPT();
                    hdr = *(unsigned int *)(p + 12);
                    w1 = *(unsigned int *)(p + 4);
                    { register unsigned int _i __asm__("$2"); _i = (hdr & 0x1ff) << 3; v0 = verts + _i; }
                    { register unsigned int _i __asm__("$2"); _i = (hdr >> 6) & 0xff8; v1 = verts + _i; }
                    { register unsigned int _i __asm__("$2"); _i = (hdr >> 15) & 0xff8; v2 = verts + _i; }
                    {
                        register unsigned int _ti __asm__("$2");
                        _ti = ((w1 << 9) >> 18) << 5;
                        te = tex_tab + _ti;
                    }
                    GTE_MFC2(17, z0);
                    GTE_MFC2(18, z1);
                    GTE_MFC2(19, z2);
                    nofog = w1 & 0x08000000;
                    GTE_NCLIP();
                    {
                        register int _c __asm__("$2");
                        _c = z0 < z1;
                        bias = (cur_hdr >> 23);
                        if (_c) z0 = z1;
                        _c = z0 < z2;
                        bias &= 0x30;
                        if (_c) z0 = z2;
                    }
                    z0 >>= shift;
                    GTE_MFC2(24, opz);
                    {
                        register int _lt __asm__("$2");
                        _lt = z0 < 4096;
                        if (!_lt) z0 = 4095;
                    }
                    cull = opz & (int)cur_hdr;
                    bias += z0;
                    if (cull >= 0) {
                        register int fog __asm__("$2");
                        register unsigned int *ot_e __asm__("$4");
                        register unsigned int *uvp __asm__("$3");
                        register unsigned int uv0 __asm__("$8");
                        register unsigned int uv1 __asm__("$6");
                        register unsigned int uv2 __asm__("$3");
                        fog = 0;
                        if (nofog == 0) {
                            register unsigned int _fi __asm__("$2");
                            _fi = z0 << 1;
                            fog = *(unsigned short *)(_fi + (unsigned int)flut);
                        }
                        __asm__ volatile (
                            ".set noreorder\n\t"
                            "lwc2 $6, 8(%0)\n\t"
                            "mtc2 %1, $8\n\t"
                            ".set reorder"
                            : : "r"(p), "r"(fog));
                        {
                            register unsigned int _o __asm__("$2");
                            _o = bias << 2;
                            ot_e = (unsigned int *)((unsigned char *)ot + _o);
                        }
                        __asm__ volatile ("nop; nop; c2 0x780010");
                        {
                            register unsigned int th __asm__("$2");
                            th = *(unsigned short *)te;
                            if (opz < 0) opz = -opz;
                            uvp = (unsigned int *)(te + 16);
                            if (th < (unsigned int)opz) uvp = (unsigned int *)(te + 4);
                        }
                        uv0 = uvp[0];
                        uv1 = uvp[1];
                        uv2 = uvp[2];
                        {
                            register int _sm __asm__("$2");
                            _sm = opz < 800;
                            ctx->clip_pkt = pkt;
                            if (!_sm) {
                                register CarRenderCtx *sc __asm__("$12");
                                { register int _md __asm__("$2"); _md = 5; ctx->subdiv_max_depth = _md; }
                                {
                                    register int _th __asm__("$2");
                                    _th = 1152;
                                    ctx->save_v2 = v2;
                                    sc = ctx;
                                    __asm__ volatile ("" : "=r"(sc) : "0"(sc));
                                    ctx->poly_ptr = p;
                                    ctx->save_count = count;
                                    ctx->save_v0 = v0;
                                    ctx->save_v1 = v1;
                                    ctx->clip_ot = ot_e;
                                    ctx->subdiv_thresh = _th;
                                }
                                *(unsigned short *)&ctx->subdiv_v[0].u = uv0;
                                *(unsigned short *)&ctx->subdiv_v[1].u = uv1;
                                *(unsigned short *)&ctx->subdiv_v[2].u = uv2;
                                GTE_SWC2_V(22, ctx->clip_rgb);
                                ctx->clip_tex = uv1;
                                SWL_OFF(uv0, ctx, 165);
                                __asm__ volatile (
                                    "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                    "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                    "swc2 $4, %4\n\tswc2 $5, %5"
                                    : "=m"(*(int *)&ctx->subdiv_v[1].pos.vx), "=m"(*(int *)&ctx->subdiv_v[1].pos.vz),
                                      "=m"(*(int *)&ctx->subdiv_v[0].pos.vx), "=m"(*(int *)&ctx->subdiv_v[0].pos.vz),
                                      "=m"(*(int *)&ctx->subdiv_v[2].pos.vx), "=m"(*(int *)&ctx->subdiv_v[2].pos.vz));
                                GTE_SWC2_V(12, ctx->subdiv_v[1].sxy);
                                GTE_SWC2_V(13, ctx->subdiv_v[0].sxy);
                                GTE_SWC2_V(14, ctx->subdiv_v[2].sxy);
                                {
                                    register int depth __asm__("$14");
                                    register SubVert **stk __asm__("$13");
                                    register SubVert *vp __asm__("$9");
                                    register SubVert *c0 __asm__("$11");
                                    register SubVert *c1 __asm__("$10");
                                    register SubVert *c2 __asm__("$8");
                                    register int i __asm__("$6");
                                    depth = 0;
                                    stk = ctx->subdiv_stk;
                                    {
                                        register unsigned char *hd __asm__("$3");
                                        register unsigned int r0 __asm__("$2");
                                        hd = (unsigned char *)ctx->clip_pkt;
                                        {
                                            register SubVert *sv __asm__("$2");
                                            sv = &ctx->subdiv_v[0]; ctx->subdiv_stk[0] = sv;
                                            sv = &ctx->subdiv_v[1]; ctx->subdiv_stk[1] = sv;
                                            sv = &ctx->subdiv_v[2]; ctx->subdiv_stk[2] = sv;
                                        }
                                        r0 = ctx->clip_rgb;
                                        __asm__ volatile ("" : "=r"(r0) : "0"(r0));
                                        vp = &ctx->subdiv_v[3];
                                        ctx->subdiv_last = hd;
                                        __asm__ volatile ("" : : : "memory");
                                        ctx->clip_pkt_out = hd;
                                        {
                                            register unsigned int _b __asm__("$3");
                                            _b = 0x08000000;
                                            __asm__ volatile ("" : "=r"(_b) : "0"(_b));
                                            ctx->subdiv_rgb = r0 | _b;
                                        }
                                    }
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
                                            : "=r"(cp), "=r"(ft3_words) : "r"(sc));
                                        rgb = sc->clip_rgb;
                                        __asm__ volatile ("" : "=r"(rgb) : "0"(rgb));
                                        LWL_OFF(clut, sc, 165);
                                        tpage = sc->clip_tex;
                                        __asm__ volatile ("" : "=r"(tpage) : "0"(tpage));
                                        i = 2;
                                        {
                                            register int prev __asm__("$4");
                                            prev = 1;
                                            do {
                                                SubVert *va;
                                                register SubVert *vm __asm__("$3");
                                                register SubVert *vb __asm__("$2");
                                                unsigned int uv_c, next_sh;
                                                int area;
                                                va = stk[i];
                                                if (prev < 0) prev = 2;
                                                {
                                                    register unsigned int _vmo __asm__("$3");
                                                    _vmo = prev << 4;
                                                    vm = (SubVert *)((char *)vp + _vmo);
                                                }
                                                {
                                                    register unsigned int _vbo __asm__("$2");
                                                    _vbo = prev << 2;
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
                                                    sc->subdiv_last = cp;
                                                    cp += 32;
                                                }
                                                i--;
                                                prev = i - 1;
                                            } while (i >= 0);
                                        }
                                        sc->clip_pkt_out = cp;
                                    }
                                    i = 3;
                                tri_pop:
                                    {
                                        register int three __asm__("$15");
                                        register int prev __asm__("$5");
                                        three = 3;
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
                                                        register unsigned int ioff __asm__("$2");
                                                        register SubVert **spp __asm__("$2");
                                                        ioff = (unsigned int)(i << 2);
                                                        spp = (SubVert **)(ioff + (unsigned int)stk);
                                                        c0 = *spp;
                                                    }
                                                    {
                                                        register unsigned int o1 __asm__("$2");
                                                        o1 = (unsigned int)(i << 4);
                                                        c1 = (SubVert *)((char *)vp + o1);
                                                    }
                                                    if (prev < 0) prev = 2;
                                                    {
                                                        register unsigned int o2 __asm__("$2");
                                                        o2 = (unsigned int)(prev << 4);
                                                        c2 = (SubVert *)((char *)vp + o2);
                                                    }
                                                }
                                                i--;
                                                GTE_LWC2(12, c1->sxy);
                                                GTE_LWC2(13, c0->sxy);
                                                GTE_LWC2(14, c2->sxy);
                                                max_d = sc->subdiv_max_depth;
                                                thresh = sc->subdiv_thresh;
                                                GTE_NCLIP();
                                                cp = (unsigned char *)sc->clip_pkt_out;
                                                can_sub = depth < max_d;
                                                LWL_OFF(clut, sc, 165);
                                                tpage = sc->clip_tex;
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
                                                    register unsigned int rgb0 __asm__("$2");
                                                    register int ft3_words __asm__("$2");
                                                    rgb0 = sc->clip_rgb;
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
                                                        sc->subdiv_last = cp;
                                                        sc->clip_pkt_out = np;
                                                    }
                                                }
                                            } while (i >= 0);
                                        }
                                    }
                                    depth--;
                                    i = sc->subdiv_idx[depth];
                                    stk -= 3;
                                    vp -= 3;
                                    if (depth >= 0) goto tri_pop;
                                    {
                                        unsigned int hsh = (unsigned int)sc->clip_pkt << 8;
                                        unsigned int *sot = (unsigned int *)sc->clip_ot;
                                        unsigned char *tail = (unsigned char *)sc->subdiv_last;
                                        unsigned int old;
                                        LWL_OFF(old, sot, 2);
                                        SWL_OFF(hsh, sot, 2);
                                        SWL_OFF(old, tail, 2);
                                    }
                                    pkt = (unsigned int *)sc->clip_pkt_out;
                                    verts = ctx->verts;
                                    ot = ctx->ot;
                                    shift = ctx->pos_shift;
                                    flut = ctx->fog_lut;
                                    tex_tab = ctx->tex_table;
                                    p = ctx->poly_ptr;
                                    count = ctx->save_count;
                                    v0 = ctx->save_v0;
                                    v1 = ctx->save_v1;
                                    v2 = ctx->save_v2;
                                    goto tri_done;
                                tri_push:
                                    {
                                        register CarRenderCtx *idxctx __asm__("$2");
                                        idxctx = (CarRenderCtx *)((char *)sc + depth);
                                        __asm__ volatile ("" : "=r"(idxctx) : "0"(idxctx));
                                        __asm__ volatile ("addiu %0, %0, 12" : "=r"(stk) : "0"(stk));
                                        vp += 3;
                                        depth++;
                                        idxctx->subdiv_idx[0] = i;
                                        stk[0] = c0;
                                        stk[1] = c1;
                                        stk[2] = c2;
                                    }
                                    goto tri_top;
                                tri_done:;
                                }
                            } else {
                                {
                                    register unsigned int _sh __asm__("$2");
                                    register unsigned int ot_next __asm__("$3");
                                    {
                                        register unsigned int _t7 __asm__("$2");
                                        _t7 = 0x07000000;
                                        pkt[0] = _t7;
                                    }
                                    _sh = (unsigned int)pkt << 8;
                                    __asm__ volatile ("" : "=r"(_sh) : "0"(_sh));
                                    pkt[3] = uv0;
                                    pkt[5] = uv1;
                                    pkt[7] = uv2;
                                    __asm__ volatile ("lwl %0, 2(%1)" : "=r"(ot_next) : "r"(ot_e));
                                    __asm__ volatile ("swl %0, 2(%1)" : : "r"(_sh), "r"(ot_e) : "memory");
                                    __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_next), "r"(pkt) : "memory");
                                }
                                GTE_SWC2_V(22, pkt[1]);
                                GTE_SWC2_V(12, pkt[4]);
                                GTE_SWC2_V(13, pkt[2]);
                                GTE_SWC2_V(14, pkt[6]);
                                pkt += 8;
                            }
                        }
                    }
                    p += 12;
                } while (count != 0);
            }
            mesh = ctx->mesh;
            ctx->pkt = pkt;
            ctx->poly_ptr = p;
        }
    }

    /* 6. POLY_FT4 */
    {
        register int count __asm__("$24");
        register unsigned char *p __asm__("$20");
        count = mesh->n_ft4;
        p = ctx->poly_ptr;
        ctx->mesh = mesh;
        if (count != 0) {
            register unsigned int *pkt __asm__("$8");
            register unsigned char *verts __asm__("$13");
            register unsigned int *ot __asm__("$19");
            register int shift __asm__("$17");
            register unsigned short *flut __asm__("$18");
            register unsigned int hdr __asm__("$11");
            register unsigned char *tex_tab __asm__("$15");
            register unsigned char *v0 __asm__("$14");
            register unsigned char *v1 __asm__("$22");
            register unsigned char *v2 __asm__("$21");
            pkt = ctx->pkt;
            verts = ctx->verts;
            ot = ctx->ot;
            shift = ctx->pos_shift;
            flut = ctx->fog_lut;
            hdr = *(unsigned int *)p;
            tex_tab = ctx->tex_table;
            { register unsigned int _i __asm__("$2"); _i = (hdr & 0x1ff) << 3; v0 = verts + _i; }
            { register unsigned int _i __asm__("$2"); _i = (hdr >> 6) & 0xff8; v1 = verts + _i; }
            { register unsigned int _i __asm__("$2"); _i = (hdr >> 15) & 0xff8; v2 = verts + _i; }
            __asm__ ("" : "=r"(count) : "0"(count));
            if (count != 0) {
                do {
                    register unsigned int cur_hdr __asm__("$6");
                    register unsigned int w1 __asm__("$12");
                    register unsigned int v3_0 __asm__("$3");
                    register unsigned int v3_1 __asm__("$4");
                    register int opz1 __asm__("$7");
                    register int z0 __asm__("$3");
                    register int z1 __asm__("$4");
                    register int z2 __asm__("$5");
                    register int z3 __asm__("$4");
                    register unsigned int nofog __asm__("$10");
                    register int bias __asm__("$9");
                    register int opz2 __asm__("$5");
                    register int cull __asm__("$6");
                    GTE_LWC2_V3_SAVE0(v1, v2, v0, *(int *)&ctx->subdiv_v[1].pos.vx, *(int *)&ctx->subdiv_v[1].pos.vz);
                    count--;
                    cur_hdr = hdr;
                    GTE_RTPT();
                    w1 = *(unsigned int *)(p + 4);
                    hdr = *(unsigned int *)(p + 12);
                    {
                        register unsigned int *v3 __asm__("$2");
                        v3 = (unsigned int *)(verts + ((w1 & 0x1ff) << 3));
                        v3_0 = v3[0];
                        v3_1 = v3[1];
                    }
                    GTE_NCLIP();
                    { register unsigned int _i __asm__("$2"); _i = (hdr & 0x1ff) << 3; v0 = verts + _i; }
                    { register unsigned int _i __asm__("$2"); _i = (hdr >> 6) & 0xff8; v1 = verts + _i; }
                    __asm__ volatile (
                        ".set noreorder\n\t"
                        "mtc2 %1, $0\n\t"
                        "mtc2 %2, $1\n\t"
                        "mfc2 %0, $24\n\t"
                        ".set reorder"
                        : "=r"(opz1) : "r"(v3_0), "r"(v3_1));
                    GTE_SWC2_V(12, pkt[4]);
                    GTE_SWC2_V(12, ctx->subdiv_v[1].sxy);
                    GTE_MFC2(17, z0);
                    GTE_MFC2(18, z1);
                    GTE_MFC2(19, z2);
                    opz1 = -opz1;
                    nofog = 0x08000000;
                    __asm__ volatile ("" : "=r"(nofog) : "0"(nofog));
                    GTE_RTPS();
                    {
                        register int _c __asm__("$2");
                        _c = z0 < z1;
                        bias = (cur_hdr >> 23);
                        if (_c) z0 = z1;
                        _c = z0 < z2;
                        bias &= 0x30;
                        if (_c) z0 = z2;
                    }
                    { register unsigned int _i __asm__("$2"); _i = (hdr >> 15) & 0xff8; v2 = verts + _i; }
                    __asm__ volatile (
                        ".set noreorder\n\t"
                        "lwc2 $6, 8(%1)\n\t"
                        "mfc2 %0, $19\n\t"
                        ".set reorder"
                        : "=r"(z3) : "r"(p));
                    cull = (int)cur_hdr & opz1;
                    __asm__ volatile ("" : "=r"(cull) : "0"(cull));
                    {
                        register int _c __asm__("$2");
                        _c = z0 < z3;
                        GTE_NCLIP();
                        if (_c) z0 = z3;
                        z0 >>= shift;
                    }
                    {
                        register int _lt __asm__("$2");
                        _lt = z0 < 4096;
                        nofog &= w1;
                        if (!_lt) z0 = 4095;
                    }
                    {
                        register int fog __asm__("$2");
                        fog = 0;
                        if (nofog == 0) {
                            register unsigned int _fi __asm__("$2");
                            _fi = z0 << 1;
                            fog = *(unsigned short *)(_fi + (unsigned int)flut);
                        }
                        GTE_MFC2(24, opz2);
                        __asm__ volatile ("mtc2 %0, $8" : : "r"(fog));
                    }
                    cull &= opz2;
                    bias += z0;
                    __asm__ volatile ("nop; nop; c2 0x780010");
                    {
                        register unsigned int _o __asm__("$2");
                        _o = bias << 2;
                        if (cull >= 0) {
                            register unsigned int *ot_e __asm__("$9");
                            register unsigned char *te __asm__("$4");
                            register int area __asm__("$6");
                            register unsigned int *uvp __asm__("$3");
                            register unsigned int uv0 __asm__("$4");
                            register unsigned int uv1 __asm__("$5");
                            register unsigned int uv2 __asm__("$3");
                            if (opz1 < 0) opz1 = -opz1;
                            ot_e = (unsigned int *)((unsigned char *)ot + _o);
                            {
                                register unsigned int _ti __asm__("$2");
                                _ti = ((w1 >> 9) & 0x3fff) << 5;
                                te = tex_tab + _ti;
                                __asm__ ("" : "=r"(te) : "0"(te));
                                if (opz2 < 0) opz2 = -opz2;
                            }
                        {
                            register unsigned int th __asm__("$2");
                            th = *(unsigned short *)te;
                            area = opz1 + opz2;
                            uvp = (unsigned int *)(te + 16);
                            if (th < (unsigned int)area) uvp = (unsigned int *)(te + 4);
                        }
                        uv0 = uvp[0];
                        uv1 = uvp[1];
                        uv2 = uvp[2];
                        {
                            register int _sm __asm__("$2");
                            _sm = area < 1568;
                            ctx->clip_pkt = pkt;
                            if (!_sm) {
                                register CarRenderCtx *sc __asm__("$12");
                                { register int _md __asm__("$2"); _md = 5; ctx->subdiv_max_depth = _md; }
                                {
                                    register int _th __asm__("$2");
                                    _th = 2048;
                                    sc = ctx;
                                    __asm__ volatile ("" : "=r"(sc) : "0"(sc));
                                    ctx->save_hdr = hdr;
                                    ctx->save_v0 = v0;
                                    ctx->clip_ot = ot_e;
                                    ctx->subdiv_thresh = _th;
                                }
                                GTE_SWC2_V(22, ctx->clip_rgb);
                                ctx->clip_tex = uv1;
                                SWL_OFF(uv0, ctx, 165);
                                *(unsigned short *)&ctx->subdiv_v[0].u = uv0;
                                *(unsigned short *)&ctx->subdiv_v[1].u = uv1;
                                *(unsigned short *)&ctx->subdiv_v[2].u = uv2;
                                SWL_OFF(uv2, ctx, 355);
                                __asm__ volatile (
                                    "swc2 $0, %0\n\tswc2 $1, %1\n\t"
                                    "swc2 $2, %2\n\tswc2 $3, %3\n\t"
                                    "swc2 $4, %4\n\tswc2 $5, %5"
                                    : "=m"(*(int *)&ctx->subdiv_v[3].pos.vx), "=m"(*(int *)&ctx->subdiv_v[3].pos.vz),
                                      "=m"(*(int *)&ctx->subdiv_v[2].pos.vx), "=m"(*(int *)&ctx->subdiv_v[2].pos.vz),
                                      "=m"(*(int *)&ctx->subdiv_v[0].pos.vx), "=m"(*(int *)&ctx->subdiv_v[0].pos.vz));
                                GTE_SWC2_V(12, ctx->subdiv_v[2].sxy);
                                GTE_SWC2_V(13, ctx->subdiv_v[0].sxy);
                                GTE_SWC2_V(14, ctx->subdiv_v[3].sxy);
                                {
                                    register int _lt2 __asm__("$2");
                                    _lt2 = area < 3136;
                                    if (_lt2) {
                                        /* Fast 1-level 2x2 quad subdivision (6 POLY_FT4s: 4 subquads + 2 T-fillers) */
                                        register unsigned int mask __asm__("$3");
                                        register unsigned int ft4_tag __asm__("$2");
                                        register unsigned char *q __asm__("$4");
                                        register unsigned int rgb __asm__("$5");
                                        register unsigned short clut_s __asm__("$6");
                                        register unsigned short tpage_s __asm__("$7");
                                        register unsigned int base_tag __asm__("$3");
                                        mask = 0x00ffffff;
                                        __asm__ volatile ("" : "=r"(mask) : "0"(mask));
                                        ft4_tag = 0x09000000;
                                        __asm__ volatile ("" : "=r"(ft4_tag) : "0"(ft4_tag));
                                        q = (unsigned char *)ctx->clip_pkt;
                                        rgb = ctx->clip_rgb;
                                        clut_s = *(unsigned short *)&ctx->clip_tex;
                                        tpage_s = *((unsigned short *)&ctx->clip_tex + 1);
                                        base_tag = ((unsigned int)q & mask) | ft4_tag;
                                        *(unsigned int *)q = base_tag + 40;
                                        *(unsigned int *)(q + 40) = base_tag + 80;
                                        *(unsigned int *)(q + 80) = base_tag + 120;
                                        *(unsigned int *)(q + 120) = base_tag + 160;
                                        *(unsigned int *)(q + 160) = base_tag + 200;
                                        *(unsigned int *)(q + 200) = base_tag;
                                        *(unsigned int *)(q + 4) = rgb;
                                        *(unsigned int *)(q + 44) = rgb;
                                        *(unsigned int *)(q + 84) = rgb;
                                        *(unsigned int *)(q + 124) = rgb;
                                        *(unsigned int *)(q + 164) = rgb;
                                        *(unsigned int *)(q + 204) = rgb;
                                        *(unsigned short *)(q + 14) = clut_s;
                                        *(unsigned short *)(q + 54) = clut_s;
                                        *(unsigned short *)(q + 94) = clut_s;
                                        *(unsigned short *)(q + 134) = clut_s;
                                        *(unsigned short *)(q + 174) = clut_s;
                                        *(unsigned short *)(q + 214) = clut_s;
                                        *(unsigned short *)(q + 22) = tpage_s;
                                        *(unsigned short *)(q + 62) = tpage_s;
                                        *(unsigned short *)(q + 102) = tpage_s;
                                        *(unsigned short *)(q + 142) = tpage_s;
                                        *(unsigned short *)(q + 182) = tpage_s;
                                        *(unsigned short *)(q + 222) = tpage_s;
                                        {
                                            register unsigned int s0 __asm__("$3");
                                            register unsigned int s1 __asm__("$2");
                                            register unsigned int s2 __asm__("$6");
                                            register unsigned int s3 __asm__("$5");
                                            s0 = ctx->subdiv_v[0].sxy;
                                            s1 = ctx->subdiv_v[1].sxy;
                                            s2 = ctx->subdiv_v[2].sxy;
                                            s3 = ctx->subdiv_v[3].sxy;
                                            *(unsigned int *)(q + 208) = s0;
                                            *(unsigned int *)(q + 24) = s0;
                                            *(unsigned int *)(q + 8) = s1;
                                            *(unsigned int *)(q + 48) = s1;
                                            *(unsigned int *)(q + 104) = s1;
                                            *(unsigned int *)(q + 88) = s2;
                                            *(unsigned int *)(q + 144) = s2;
                                            *(unsigned int *)(q + 128) = s3;
                                            *(unsigned int *)(q + 168) = s3;
                                            *(unsigned int *)(q + 224) = s3;
                                        }
                                        {
                                            register unsigned short u0 __asm__("$3");
                                            register unsigned short u1 __asm__("$2");
                                            register unsigned short u2 __asm__("$6");
                                            register unsigned short u3 __asm__("$5");
                                            u0 = *(unsigned short *)&ctx->subdiv_v[0].u;
                                            u1 = *(unsigned short *)&ctx->subdiv_v[1].u;
                                            u2 = *(unsigned short *)&ctx->subdiv_v[2].u;
                                            u3 = *(unsigned short *)&ctx->subdiv_v[3].u;
                                            *(unsigned short *)(q + 212) = u0;
                                            *(unsigned short *)(q + 28) = u0;
                                            *(unsigned short *)(q + 12) = u1;
                                            *(unsigned short *)(q + 52) = u1;
                                            *(unsigned short *)(q + 108) = u1;
                                            *(unsigned short *)(q + 92) = u2;
                                            *(unsigned short *)(q + 148) = u2;
                                            *(unsigned short *)(q + 132) = u3;
                                            *(unsigned short *)(q + 172) = u3;
                                            *(unsigned short *)(q + 228) = u3;
                                        }
                                        {
                                            register int a0 __asm__("$8");
                                            register int a1 __asm__("$7");
                                            register int a2 __asm__("$3");
                                            register int a3 __asm__("$5");
                                            register int edge_sum __asm__("$6");
                                            register int mid __asm__("$2");
                                            a0 = ctx->subdiv_v[0].pos.vx;
                                            a1 = ctx->subdiv_v[1].pos.vx;
                                            a2 = ctx->subdiv_v[2].pos.vx;
                                            a3 = ctx->subdiv_v[3].pos.vx;
                                            edge_sum = a0 + a1;
                                            mid = (edge_sum + a2 + a3) >> 2;
                                            a1 += a2;
                                            a2 += a3;
                                            a3 += a0;
                                            a0 = ctx->subdiv_v[0].pos.vy;
                                            a1 >>= 1;
                                            ctx->subdiv_v[6].pos.vx = a1;
                                            a1 = ctx->subdiv_v[1].pos.vy;
                                            a2 >>= 1;
                                            ctx->subdiv_v[7].pos.vx = a2;
                                            a2 = ctx->subdiv_v[2].pos.vy;
                                            a3 >>= 1;
                                            ctx->subdiv_v[8].pos.vx = a3;
                                            a3 = ctx->subdiv_v[3].pos.vy;
                                            edge_sum >>= 1;
                                            ctx->subdiv_v[4].pos.vx = mid;
                                            ctx->subdiv_v[5].pos.vx = edge_sum;
                                            edge_sum = a0 + a1;
                                            mid = (edge_sum + a2 + a3) >> 2;
                                            a1 += a2;
                                            a2 += a3;
                                            a3 += a0;
                                            ctx->subdiv_v[4].pos.vy = mid;
                                            __asm__ volatile ("" : : : "memory");
                                            a0 = ctx->subdiv_v[0].pos.vz;
                                            a1 >>= 1;
                                            ctx->subdiv_v[6].pos.vy = a1;
                                            a1 = ctx->subdiv_v[1].pos.vz;
                                            a2 >>= 1;
                                            ctx->subdiv_v[7].pos.vy = a2;
                                            a2 = ctx->subdiv_v[2].pos.vz;
                                            a3 >>= 1;
                                            ctx->subdiv_v[8].pos.vy = a3;
                                            a3 = ctx->subdiv_v[3].pos.vz;
                                            edge_sum >>= 1;
                                            ctx->subdiv_v[5].pos.vy = edge_sum;
                                            edge_sum = a0 + a1;
                                            mid = (edge_sum + a2 + a3) >> 2;
                                            ctx->subdiv_v[4].pos.vz = mid;
                                            ctx->subdiv_v[5].pos.vz = edge_sum >> 1;
                                            ctx->subdiv_v[6].pos.vz = (a1 + a2) >> 1;
                                            ctx->subdiv_v[7].pos.vz = (a2 + a3) >> 1;
                                            ctx->subdiv_v[8].pos.vz = (a3 + a0) >> 1;
                                        }
                                        __asm__ volatile (
                                            ".set noreorder\n\t"
                                            "lwc2 $0, 388(%0)\n\t"
                                            "lwc2 $1, 392(%0)\n\t"
                                            "lwc2 $2, 404(%0)\n\t"
                                            "lwc2 $3, 408(%0)\n\t"
                                            "lwc2 $4, 420(%0)\n\t"
                                            "lwc2 $5, 424(%0)\n\t"
                                            ".set reorder"
                                            : : "r"(sc));
                                        {
                                            register unsigned int u0 __asm__("$8");
                                            register unsigned int u1 __asm__("$7");
                                            register unsigned int u2 __asm__("$5");
                                            register unsigned int u3 __asm__("$6");
                                            register unsigned int s01 __asm__("$3");
                                            register unsigned int mid __asm__("$2");
                                            u0 = ctx->subdiv_v[0].u;
                                            u1 = ctx->subdiv_v[1].u;
                                            GTE_RTPT();
                                            u2 = ctx->subdiv_v[2].u;
                                            u3 = ctx->subdiv_v[3].u;
                                            s01 = u0 + u1;
                                            mid = (s01 + u2 + u3) >> 2;
                                            s01 >>= 1;
                                            u1 = (u1 + u2) >> 1;
                                            u2 = (u2 + u3) >> 1;
                                            u3 = (u3 + u0) >> 1;
                                            ctx->subdiv_v[4].u = mid;
                                            ctx->subdiv_v[5].u = s01;
                                            ctx->subdiv_v[6].u = u1;
                                            ctx->subdiv_v[7].u = u2;
                                            ctx->subdiv_v[8].u = u3;
                                        }
                                        GTE_SWC2_V(12, *(unsigned int *)(q + 16));
                                        GTE_SWC2_V(12, *(unsigned int *)(q + 56));
                                        GTE_SWC2_V(13, *(unsigned int *)(q + 96));
                                        GTE_SWC2_V(13, *(unsigned int *)(q + 152));
                                        GTE_SWC2_V(13, *(unsigned int *)(q + 192));
                                        GTE_SWC2_V(14, *(unsigned int *)(q + 136));
                                        GTE_SWC2_V(14, *(unsigned int *)(q + 176));
                                        __asm__ volatile (
                                            ".set noreorder\n\t"
                                            "lwc2 $0, 436(%0)\n\t"
                                            "lwc2 $1, 440(%0)\n\t"
                                            "lwc2 $2, 372(%0)\n\t"
                                            "lwc2 $3, 376(%0)\n\t"
                                            ".set reorder"
                                            : : "r"(sc));
                                        {
                                            register unsigned int v0u __asm__("$8");
                                            register unsigned int v1u __asm__("$7");
                                            register unsigned int v2u __asm__("$5");
                                            register unsigned int v3u __asm__("$6");
                                            register unsigned int s01 __asm__("$3");
                                            register unsigned int mid __asm__("$2");
                                            v0u = ctx->subdiv_v[0].v;
                                            v1u = ctx->subdiv_v[1].v;
                                            GTE_RTPT();
                                            v2u = ctx->subdiv_v[2].v;
                                            v3u = ctx->subdiv_v[3].v;
                                            s01 = v0u + v1u;
                                            mid = (s01 + v2u + v3u) >> 2;
                                            s01 >>= 1;
                                            v1u = (v1u + v2u) >> 1;
                                            v2u = (v2u + v3u) >> 1;
                                            v3u = (v3u + v0u) >> 1;
                                            ctx->subdiv_v[4].v = mid;
                                            ctx->subdiv_v[5].v = s01;
                                            ctx->subdiv_v[6].v = v1u;
                                            ctx->subdiv_v[7].v = v2u;
                                            ctx->subdiv_v[8].v = v3u;
                                        }
                                        GTE_SWC2_V(12, *(unsigned int *)(q + 216));
                                        GTE_SWC2_V(12, *(unsigned int *)(q + 32));
                                        GTE_SWC2_V(12, *(unsigned int *)(q + 72));
                                        GTE_SWC2_V(13, *(unsigned int *)(q + 64));
                                        GTE_SWC2_V(13, *(unsigned int *)(q + 112));
                                        GTE_SWC2_V(13, *(unsigned int *)(q + 184));
                                        GTE_SWC2_V(13, *(unsigned int *)(q + 232));
                                        {
                                            register unsigned short m4 __asm__("$2");
                                            register unsigned short m5 __asm__("$6");
                                            register unsigned short m6 __asm__("$3");
                                            register unsigned short m7 __asm__("$7");
                                            register unsigned short m8 __asm__("$5");
                                            m4 = *(unsigned short *)&ctx->subdiv_v[4].u;
                                            m5 = *(unsigned short *)&ctx->subdiv_v[5].u;
                                            m6 = *(unsigned short *)&ctx->subdiv_v[6].u;
                                            m7 = *(unsigned short *)&ctx->subdiv_v[7].u;
                                            m8 = *(unsigned short *)&ctx->subdiv_v[8].u;
                                            *(unsigned short *)(q + 68) = m4;
                                            *(unsigned short *)(q + 116) = m4;
                                            *(unsigned short *)(q + 188) = m4;
                                            *(unsigned short *)(q + 236) = m4;
                                            *(unsigned short *)(q + 20) = m5;
                                            *(unsigned short *)(q + 60) = m5;
                                            *(unsigned short *)(q + 100) = m6;
                                            *(unsigned short *)(q + 156) = m6;
                                            *(unsigned short *)(q + 196) = m6;
                                            *(unsigned short *)(q + 140) = m7;
                                            *(unsigned short *)(q + 180) = m7;
                                            *(unsigned short *)(q + 220) = m8;
                                            *(unsigned short *)(q + 36) = m8;
                                            *(unsigned short *)(q + 76) = m8;
                                        }
                                        {
                                            register unsigned int *sot __asm__("$5");
                                            register unsigned int old __asm__("$3");
                                            register unsigned int qsh __asm__("$2");
                                            sot = (unsigned int *)ctx->clip_ot;
                                            {
                                                register unsigned char *qt __asm__("$2");
                                                qt = q + 200;
                                                ctx->subdiv_last = qt;
                                                qt = q + 240;
                                                ctx->clip_pkt_out = qt;
                                            }
                                            __asm__ volatile ("" : "=r"(q) : "0"(q));
                                            qsh = (unsigned int)q << 8;
                                            LWL_OFF(old, sot, 2);
                                            SWL_OFF(qsh, sot, 2);
                                            SWL_OFF(old, q, 202);
                                        }
                                    } else {
                                            {
                                                register int depth __asm__("$15");
                                                register SubVert **stk __asm__("$14");
                                                register SubVert *vp __asm__("$11");
                                                register SubVert *c0 __asm__("$13");
                                                register SubVert *c1 __asm__("$8");
                                                register SubVert *c2 __asm__("$10");
                                                register SubVert *c3 __asm__("$9");
                                                register int i __asm__("$7");
                                                goto quad_init;
                                            quad_push:
                                                {
                                                    register CarRenderCtx *idxctx __asm__("$2");
                                                    idxctx = (CarRenderCtx *)((char *)sc + depth);
                                                    __asm__ volatile ("" : "=r"(idxctx) : "0"(idxctx));
                                                    __asm__ volatile ("addiu %0, %0, 16" : "=r"(stk) : "0"(stk));
                                                    vp += 5;
                                                    depth++;
                                                    idxctx->subdiv_idx[0] = i;
                                                    stk[0] = c0;
                                                    stk[1] = c1;
                                                    stk[2] = c2;
                                                    stk[3] = c3;
                                                }
                                                goto quad_top;
                                            quad_init:

                                            {
                                                register unsigned int mask __asm__("$5");
                                                mask = 0xf7ffffff;
                                                __asm__ volatile ("" : "=r"(mask) : "0"(mask));
                                                depth = 0;
                                                stk = sc->subdiv_stk;
                                                vp = &sc->subdiv_v[4];
                                                {
                                                    register unsigned char *hd __asm__("$4");
                                                    register unsigned int r0 __asm__("$3");
                                                    hd = (unsigned char *)sc->clip_pkt;
                                                    r0 = sc->clip_rgb;
                                                    sc->subdiv_stk[0] = &sc->subdiv_v[0];
                                                    sc->subdiv_stk[1] = &sc->subdiv_v[1];
                                                    sc->subdiv_stk[2] = &sc->subdiv_v[2];
                                                    sc->subdiv_stk[3] = &sc->subdiv_v[3];
                                                    r0 &= mask;
                                                    sc->subdiv_last = hd;
                                                    sc->clip_pkt_out = hd;
                                                    sc->subdiv_rgb = r0;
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
                                                    int z1p = p1->pos.vz, z2p = p2->pos.vz, z0p = p0->pos.vz, z3p = p3->pos.vz;
                                                    vp[2].pos.vz = (z1p + z2p) >> 1;
                                                    vp[4].pos.vz = (z3p + z0p) >> 1;
                                                    vp[1].pos.vz = (z0p + z1p) >> 1;
                                                    vp[3].pos.vz = (z2p + z3p) >> 1;
                                                    vp[0].pos.vz = (z0p + z1p + z2p + z3p) >> 2;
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
                                                    : "=r"(cp), "=r"(ft3_words) : "r"(sc));
                                                LWL_OFF(clut, sc, 165);
                                                tpage = sc->clip_tex;
                                                __asm__ volatile ("" : "=r"(tpage) : "0"(tpage));
                                                ei = 3;
                                                do {
                                                    register SubVert *vb __asm__("$3");
                                                    register SubVert *va __asm__("$5");
                                                    SubVert *vm;
                                                    unsigned int uv_m;
                                                    int earea;
                                                    vb = stk[1];
                                                    va = stk[0];
                                                    vm = &vp[1];
                                                    if (ei == 0) vb = stk[-3];
                                                    GTE_LWC2(12, va->sxy);
                                                    GTE_LWC2(13, vb->sxy);
                                                    GTE_LWC2(14, vm->sxy);
                                                    ei--;
                                                    stk++;
                                                    GTE_NCLIP();
                                                    {
                                                        unsigned int rgb1 = sc->subdiv_rgb;
                                                        LWR_OFF(clut, va, 2);
                                                        *(unsigned int *)(cp + 4) = rgb1;
                                                    }
                                                    LWR_OFF(tpage, vb, 2);
                                                    *(unsigned int *)(cp + 12) = clut;
                                                    LWR_NEW(uv_m, vm, 2);
                                                    *(unsigned int *)(cp + 20) = tpage;
                                                    *(unsigned int *)(cp + 28) = uv_m;
                                                    GTE_MFC2(24, earea);
                                                    GTE_SWC2(12, *(unsigned int *)(cp + 8));
                                                    GTE_SWC2(13, *(unsigned int *)(cp + 16));
                                                    if (earea != 0) {
                                                        unsigned char *np;
                                                        unsigned int nsh;
                                                        GTE_SWC2_V(14, *(unsigned int *)(cp + 24));
                                                        __asm__ volatile ("" : "=r"(cp) : "0"(cp));
                                                        np = cp + 32;
                                                        nsh = (unsigned int)np << 8;
                                                        cp[3] = ft3_words;
                                                        SWL_OFF(nsh, cp, 2);
                                                        sc->subdiv_last = cp;
                                                        cp = np;
                                                    }
                                                    vp++;
                                                } while (ei >= 0);
                                                sc->clip_pkt_out = cp;
                                                stk -= 4;
                                                vp -= 4;
                                            }
                                            i = 3;
                                        quad_pop:
                                            {
                                                register int prev __asm__("$3");
                                                prev = i - 1;
                                                if (i >= 0) {
                                                    do {
                                                        prev &= 3;
                                                        if ((i & 1) == 0) {
                                                            register unsigned int o __asm__("$2");
                                                            o = i << 2; c0 = *(SubVert **)(o + (unsigned int)stk);
                                                            o = (i << 4) + 16; c1 = (SubVert *)((char *)vp + o);
                                                            c2 = &vp[0];
                                                            o = (prev << 4) + 16; c3 = (SubVert *)((char *)vp + o);
                                                        } else {
                                                            register unsigned int o __asm__("$2");
                                                            o = (prev << 4) + 16; c0 = (SubVert *)((char *)vp + o);
                                                            o = i << 2; c1 = *(SubVert **)(o + (unsigned int)stk);
                                                            o = (i << 4) + 16; c2 = (SubVert *)((char *)vp + o);
                                                            c3 = &vp[0];
                                                        }
                                                        i--;
                                                        {
                                                            register unsigned char *cp __asm__("$5");
                                                            register unsigned int clut __asm__("$2");
                                                            register unsigned int tpage __asm__("$3");
                                                            register int a1 __asm__("$4");
                                                            register int a2 __asm__("$2");
                                                            register int max_d __asm__("$3");
                                                            register int thresh __asm__("$6");
                                                            GTE_LWC2(12, c1->sxy);
                                                            GTE_LWC2(13, c0->sxy);
                                                            GTE_LWC2(14, c2->sxy);
                                                            cp = (unsigned char *)sc->clip_pkt_out;
                                                            {
                                                                unsigned int rgb0 = sc->clip_rgb;
                                                                GTE_NCLIP();
                                                                *(unsigned int *)(cp + 4) = rgb0;
                                                            }
                                                            LWL_OFF(clut, sc, 165);
                                                            tpage = sc->clip_tex;
                                                            LWR_OFF(clut, c1, 2);
                                                            LWR_OFF(tpage, c0, 2);
                                                            *(unsigned int *)(cp + 12) = clut;
                                                            *(unsigned int *)(cp + 20) = tpage;
                                                            LWR_NEW(clut, c2, 2);
                                                            GTE_MFC2(24, a1);
                                                            GTE_LWC2(12, c3->sxy);
                                                            LWR_NEW(tpage, c3, 2);
                                                            *(unsigned int *)(cp + 28) = clut;
                                                            {
                                                                register unsigned int s1 __asm__("$2");
                                                                s1 = c1->sxy;
                                                                GTE_NCLIP();
                                                                *(unsigned int *)(cp + 36) = tpage;
                                                                *(unsigned int *)(cp + 8) = s1;
                                                            }
                                                            {
                                                                register int ft4_words __asm__("$2");
                                                                ft4_words = 9;
                                                                __asm__ volatile ("" : "=r"(ft4_words) : "0"(ft4_words));
                                                                cp[3] = ft4_words;
                                                            }
                                                            {
                                                                register unsigned int nsh __asm__("$2");
                                                                nsh = (unsigned int)(cp + 40) << 8;
                                                                SWL_OFF(nsh, cp, 2);
                                                            }
                                                            max_d = sc->subdiv_max_depth;
                                                            GTE_MFC2(24, a2);
                                                            thresh = sc->subdiv_thresh;
                                                            __asm__ volatile ("" : "=r"(thresh) : "0"(thresh));
                                                            a2 = a1 - a2;
                                                            GTE_SWC2(13, *(unsigned int *)(cp + 16));
                                                            if (a2 < 0) a2 = -a2;
                                                            if (a2 >= thresh && depth < max_d) {
                                                                goto quad_push;
                                                            }
                                                            GTE_SWC2_V(14, *(unsigned int *)(cp + 24));
                                                            GTE_SWC2_V(12, *(unsigned int *)(cp + 32));
                                                            {
                                                                register unsigned char *np __asm__("$2");
                                                                prev = i - 1;
                                                                np = cp + 40;
                                                                sc->subdiv_last = cp;
                                                                sc->clip_pkt_out = np;
                                                            }
                                                        }
                                                    } while (i >= 0);
                                                }
                                            }
                                            depth--;
                                            i = sc->subdiv_idx[depth];
                                            stk -= 4;
                                            vp -= 5;
                                            if (depth >= 0) goto quad_pop;
                                            {
                                                unsigned int hsh = (unsigned int)sc->clip_pkt << 8;
                                                unsigned int *sot = (unsigned int *)sc->clip_ot;
                                                unsigned char *tail = (unsigned char *)sc->subdiv_last;
                                                unsigned int old;
                                                LWL_OFF(old, sot, 2);
                                                SWL_OFF(hsh, sot, 2);
                                                SWL_OFF(old, tail, 2);
                                            }
                                            }
                                    }
                                }
                                pkt = (unsigned int *)sc->clip_pkt_out;
                                verts = ctx->verts;
                                ot = ctx->ot;
                                flut = ctx->fog_lut;
                                shift = ctx->pos_shift;
                                tex_tab = ctx->tex_table;
                                hdr = ctx->save_hdr;
                                v0 = ctx->save_v0;
                            } else {
                                pkt[0] = 0x09000000;
                                pkt[3] = uv0;
                                pkt[5] = uv1;
                                pkt[9] = uv2;
                                SWL_OFF(uv2, pkt, 29);
                                GTE_SWC2_V(12, pkt[8]);
                                GTE_SWC2_V(13, pkt[2]);
                                GTE_SWC2_V(14, pkt[6]);
                                ADD_PRIM(ot_e, pkt);
                                GTE_SWC2_V(22, pkt[1]);
                                pkt += 10;
                            }
                        }
                        }
                    }
                    p += 12;
                } while (count != 0);
            }
            mesh = ctx->mesh;
            ctx->pkt = pkt;
            ctx->poly_ptr = p;
        }
    }

    /* 7. POLY_GT3 */
    {
        register int count __asm__("$14");
        register unsigned char *p __asm__("$12");
        count = mesh->n_gt3;
        p = ctx->poly_ptr;
        ctx->mesh = mesh;
        if (count != 0) {
            register unsigned int hdr __asm__("$10");
            register unsigned int *pkt __asm__("$8");
            register unsigned char *verts __asm__("$15");
            register unsigned int *ot __asm__("$22");
            register int shift __asm__("$21");
            register unsigned short *flut __asm__("$20");
            register unsigned char *tex_tab __asm__("$19");
            register unsigned char *v0 __asm__("$25");
            register unsigned char *v1 __asm__("$24");
            register unsigned char *v2 __asm__("$17");
            hdr = *(unsigned int *)p;
            pkt = ctx->pkt;
            verts = ctx->verts;
            ot = ctx->ot;
            shift = ctx->pos_shift;
            flut = ctx->fog_lut;
            tex_tab = ctx->tex_table;
            { register unsigned int _i __asm__("$2"); _i = (hdr & 0x1ff) << 3; v0 = verts + _i; }
            { register unsigned int _i __asm__("$2"); _i = (hdr >> 6) & 0xff8; v1 = verts + _i; }
            { register unsigned int _i __asm__("$2"); _i = (hdr >> 15) & 0xff8; v2 = verts + _i; }
            __asm__ ("" : "=r"(count) : "0"(count));
            if (count != 0) {
                register unsigned int tmask __asm__("$18");
                tmask = 0x007ffe00;
                __asm__ volatile ("" : "=r"(tmask) : "0"(tmask));
                do {
                    register unsigned int cur_hdr __asm__("$11");
                    register unsigned int w1 __asm__("$3");
                    register unsigned char *te __asm__("$13");
                    register int z0 __asm__("$4");
                    register int z1 __asm__("$5");
                    register int z2 __asm__("$9");
                    register unsigned int nofog __asm__("$6");
                    register int bias __asm__("$7");
                    register int opz __asm__("$3");
                    register int cull __asm__("$2");
                    GTE_LOAD_V012(v1, v0, v2);
                    count--;
                    cur_hdr = hdr;
                    GTE_RTPT();
                    hdr = *(unsigned int *)(p + 20);
                    w1 = *(unsigned int *)(p + 4);
                    { register unsigned int _i __asm__("$2"); _i = (hdr & 0x1ff) << 3; v0 = verts + _i; }
                    { register unsigned int _i __asm__("$2"); _i = (hdr >> 6) & 0xff8; v1 = verts + _i; }
                    { register unsigned int _i __asm__("$2"); _i = (hdr >> 15) & 0xff8; v2 = verts + _i; }
                    {
                        register unsigned int _ti __asm__("$2");
                        _ti = (w1 & tmask) >> 4;
                        te = tex_tab + _ti;
                    }
                    GTE_MFC2(17, z0);
                    GTE_MFC2(18, z1);
                    GTE_MFC2(19, z2);
                    nofog = w1 & 0x08000000;
                    GTE_NCLIP();
                    {
                        register int _c __asm__("$2");
                        _c = z0 < z1;
                        bias = (cur_hdr >> 23);
                        if (_c) z0 = z1;
                        _c = z0 < z2;
                        bias &= 0x30;
                        if (_c) z0 = z2;
                    }
                    z0 >>= shift;
                    GTE_MFC2(24, opz);
                    {
                        register int _lt __asm__("$2");
                        _lt = z0 < 4096;
                        if (!_lt) z0 = 4095;
                    }
                    cull = opz & (int)cur_hdr;
                    bias += z0;
                    if (cull >= 0) {
                        register int fog __asm__("$5");
                        register unsigned int c0 __asm__("$2");
                        register unsigned int *ot_e __asm__("$5");
                        register unsigned int *uvp __asm__("$4");
                        register unsigned int uv0 __asm__("$2");
                        register unsigned int uv1 __asm__("$3");
                        register unsigned int uv2 __asm__("$4");
                        register unsigned int gt3_tag __asm__("$23");
                        fog = 0;
                        if (nofog == 0) {
                            register unsigned int _fi __asm__("$2");
                            _fi = z0 << 1;
                            fog = *(unsigned short *)(_fi + (unsigned int)flut);
                        }
                        c0 = *(unsigned int *)(p + 8);
                        __asm__ volatile (
                            ".set noreorder\n\t"
                            "lwc2 $21, 12(%0)\n\t"
                            "lwc2 $22, 16(%0)\n\t"
                            "mtc2 %1, $6\n\t"
                            "mtc2 %1, $20\n\t"
                            "mtc2 %2, $8\n\t"
                            ".set reorder"
                            : : "r"(p), "r"(c0), "r"(fog));
                        {
                            register unsigned int _o __asm__("$2");
                            _o = bias << 2;
                            ot_e = (unsigned int *)((unsigned char *)ot + _o);
                        }
                        __asm__ volatile ("nop; nop; c2 0xf8002a");
                        {
                            register unsigned int th __asm__("$2");
                            th = *(unsigned short *)te;
                            if (opz < 0) opz = -opz;
                            uvp = (unsigned int *)(te + 16);
                            if (th < (unsigned int)opz) uvp = (unsigned int *)(te + 4);
                        }
                        uv0 = uvp[0];
                        uv1 = uvp[1];
                        uv2 = uvp[2];
                        {
                            register unsigned int _sh __asm__("$2");
                            register unsigned int ot_next __asm__("$3");
                            gt3_tag = 0x09000000;
                            pkt[0] = gt3_tag;
                            pkt[3] = uv0;
                            _sh = (unsigned int)pkt << 8;
                            __asm__ volatile ("" : "=r"(_sh) : "0"(_sh));
                            pkt[6] = uv1;
                            pkt[9] = uv2;
                            __asm__ volatile ("lwl %0, 2(%1)" : "=r"(ot_next) : "r"(ot_e));
                            __asm__ volatile ("swl %0, 2(%1)" : : "r"(_sh), "r"(ot_e) : "memory");
                            __asm__ volatile ("swl %0, 2(%1)" : : "r"(ot_next), "r"(pkt) : "memory");
                        }
                        GTE_SWC2_V(20, pkt[1]);
                        GTE_SWC2_V(21, pkt[4]);
                        GTE_SWC2_V(22, pkt[7]);
                        GTE_SWC2_V(12, pkt[5]);
                        GTE_SWC2_V(13, pkt[2]);
                        GTE_SWC2_V(14, pkt[8]);
                        pkt += 10;
                    }
                    p += 20;
                } while (count != 0);
            }
            mesh = ctx->mesh;
            ctx->pkt = pkt;
            ctx->poly_ptr = p;
        }
    }

    /* 8. POLY_GT4 */
    {
        register int count __asm__("$15");
        register unsigned char *p __asm__("$11");
        count = mesh->n_gt4;
        p = ctx->poly_ptr;
        ctx->mesh = mesh;
        if (count != 0) {
            register unsigned int hdr __asm__("$12");
            register unsigned int *pkt __asm__("$7");
            register unsigned char *verts __asm__("$14");
            register unsigned int *ot __asm__("$21");
            register int shift __asm__("$20");
            register unsigned short *flut __asm__("$19");
            register unsigned char *tex_tab __asm__("$18");
            register unsigned char *v0 __asm__("$25");
            register unsigned char *v1 __asm__("$24");
            register unsigned char *v2 __asm__("$17");
            hdr = *(unsigned int *)p;
            pkt = ctx->pkt;
            verts = ctx->verts;
            ot = ctx->ot;
            shift = ctx->pos_shift;
            flut = ctx->fog_lut;
            tex_tab = ctx->tex_table;
            { register unsigned int _i __asm__("$2"); _i = (hdr & 0x1ff) << 3; v0 = verts + _i; }
            { register unsigned int _i __asm__("$2"); _i = (hdr >> 6) & 0xff8; v1 = verts + _i; }
            { register unsigned int _i __asm__("$2"); _i = (hdr >> 15) & 0xff8; v2 = verts + _i; }
            __asm__ ("" : "=r"(count) : "0"(count));
            if (count != 0) {
                do {
                    register unsigned int cur_hdr __asm__("$10");
                    register unsigned int w1 __asm__("$13");
                    register unsigned int v3_0 __asm__("$3");
                    register unsigned int v3_1 __asm__("$4");
                    register int opz1 __asm__("$9");
                    register int z0 __asm__("$3");
                    register int z1 __asm__("$4");
                    register int z2 __asm__("$5");
                    register int z3 __asm__("$4");
                    register unsigned int nofog __asm__("$8");
                    register int bias __asm__("$6");
                    register int opz2 __asm__("$8");
                    register int cull __asm__("$5");
                    GTE_LOAD_V012(v1, v2, v0);
                    count--;
                    cur_hdr = hdr;
                    GTE_RTPT();
                    w1 = *(unsigned int *)(p + 4);
                    hdr = *(unsigned int *)(p + 24);
                    {
                        register unsigned int *v3 __asm__("$2");
                        v3 = (unsigned int *)(verts + ((w1 & 0x1ff) << 3));
                        v3_0 = v3[0];
                        v3_1 = v3[1];
                    }
                    GTE_NCLIP();
                    { register unsigned int _i __asm__("$2"); _i = (hdr & 0x1ff) << 3; v0 = verts + _i; }
                    { register unsigned int _i __asm__("$2"); _i = (hdr >> 6) & 0xff8; v1 = verts + _i; }
                    __asm__ volatile (
                        ".set noreorder\n\t"
                        "mtc2 %1, $0\n\t"
                        "mtc2 %2, $1\n\t"
                        "mfc2 %0, $24\n\t"
                        ".set reorder"
                        : "=r"(opz1) : "r"(v3_0), "r"(v3_1));
                    GTE_SWC2_V(12, pkt[5]);
                    GTE_MFC2(17, z0);
                    GTE_MFC2(18, z1);
                    GTE_MFC2(19, z2);
                    opz1 = -opz1;
                    nofog = 0x08000000;
                    __asm__ volatile ("" : "=r"(nofog) : "0"(nofog));
                    GTE_RTPS();
                    {
                        register int _c __asm__("$2");
                        _c = z0 < z1;
                        bias = (cur_hdr >> 23);
                        if (_c) z0 = z1;
                        _c = z0 < z2;
                        bias &= 0x30;
                        if (_c) z0 = z2;
                    }
                    { register unsigned int _i __asm__("$2"); _i = (hdr >> 15) & 0xff8; v2 = verts + _i; }
                    __asm__ volatile (
                        ".set noreorder\n\t"
                        "lwc2 $6, 8(%1)\n\t"
                        "mfc2 %0, $19\n\t"
                        ".set reorder"
                        : "=r"(z3) : "r"(p));
                    cull = (int)cur_hdr & opz1;
                    __asm__ volatile ("" : "=r"(cull) : "0"(cull));
                    {
                        register int _c __asm__("$2");
                        _c = z0 < z3;
                        GTE_NCLIP();
                        if (_c) z0 = z3;
                        z0 >>= shift;
                    }
                    {
                        register int _lt __asm__("$2");
                        _lt = z0 < 4096;
                        nofog &= w1;
                        if (!_lt) z0 = 4095;
                    }
                    {
                        register int fog __asm__("$2");
                        fog = 0;
                        if (nofog == 0) {
                            register unsigned int _fi __asm__("$2");
                            _fi = z0 << 1;
                            fog = *(unsigned short *)(_fi + (unsigned int)flut);
                        }
                        GTE_MFC2(24, opz2);
                        __asm__ volatile ("mtc2 %0, $8" : : "r"(fog));
                    }
                    cull &= opz2;
                    bias += z0;
                    __asm__ volatile ("nop; nop; c2 0x780010");
                    if (cull >= 0) {
                        register unsigned int *ot_e __asm__("$10");
                        register unsigned int c1 __asm__("$2");
                        register unsigned int c2 __asm__("$3");
                        register unsigned int c3 __asm__("$4");
                        register unsigned char *te __asm__("$4");
                        register unsigned int *uvp __asm__("$6");
                        register unsigned int uv0 __asm__("$4");
                        register unsigned int uv1 __asm__("$5");
                        register unsigned int uv2 __asm__("$3");
                        {
                            register unsigned int _o __asm__("$2");
                            _o = bias << 2;
                            ot_e = (unsigned int *)((unsigned char *)ot + _o);
                        }
                        c1 = *(unsigned int *)(p + 12);
                        c2 = *(unsigned int *)(p + 16);
                        c3 = *(unsigned int *)(p + 20);
                        GTE_SWC2_V(22, pkt[1]);
                        __asm__ volatile (
                            ".set noreorder\n\t"
                            "mtc2 %0, $20\n\t"
                            "mtc2 %1, $21\n\t"
                            "mtc2 %2, $22\n\t"
                            ".set reorder"
                            : : "r"(c1), "r"(c2), "r"(c3));
                        __asm__ volatile ("nop; nop; c2 0xf8002a");
                        {
                            register unsigned int _ti __asm__("$2");
                            _ti = w1 >> 9;
                            __asm__ ("" : "=r"(_ti) : "0"(_ti));
                            if (opz1 < 0) opz1 = -opz1;
                            _ti = (_ti & 0x3fff) << 5;
                            te = tex_tab + _ti;
                            __asm__ ("" : "=r"(te) : "0"(te));
                            if (opz2 < 0) opz2 = -opz2;
                        }
                        {
                            register unsigned int th __asm__("$2");
                            register unsigned int area __asm__("$3");
                            th = *(unsigned short *)te;
                            area = opz1 + opz2;
                            uvp = (unsigned int *)(te + 16);
                            if (th < area) uvp = (unsigned int *)(te + 4);
                        }
                        uv0 = uvp[0];
                        uv1 = uvp[1];
                        uv2 = uvp[2];
                        pkt[0] = 0x0c000000;
                        pkt[3] = uv0;
                        pkt[6] = uv1;
                        pkt[12] = uv2;
                        SWL_OFF(uv2, pkt, 37);
                        GTE_SWC2_V(12, pkt[11]);
                        GTE_SWC2_V(13, pkt[2]);
                        GTE_SWC2_V(14, pkt[8]);
                        ADD_PRIM(ot_e, pkt);
                        GTE_SWC2_V(20, pkt[4]);
                        GTE_SWC2_V(21, pkt[10]);
                        GTE_SWC2_V(22, pkt[7]);
                        pkt += 13;
                    }
                    p += 24;
                } while (count != 0);
            }
            mesh = ctx->mesh;
            ctx->pkt = pkt;
            ctx->poly_ptr = p;
        }
    }

    next_poly = draw_course_billboards(ctx, ctx->poly_ptr, mesh->n_extra1);
    draw_course_light_flares(ctx, next_poly, mesh->n_extra2);
}
