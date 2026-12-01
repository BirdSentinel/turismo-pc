#include <sys/types.h>
#include <libgte.h>

extern unsigned int *g_gtmenu_pkt_ptr;

void matrix_negate_y_row(short *, short *);
void gtmenu_matrix_transpose(short *, short *);
void gtmenu_matrix_mul(short *, short *, short *);
int select_model_lod(void *, int *, int);
void gte_set_rot_mat_neg_y(short *);
void gtmenu_matrix_scale(short *, short *, int);
void matrix_shift_right(short *, short *, int);
void gte_load_light_matrices(void *);
unsigned int frustum_test_bbox_3d(void *, void *, int);
void gte_rotate_svector(SVECTOR *, short *, SVECTOR *);
void model_draw_unclipped(void *, void *);
void model_draw_clipped(void *, void *);

typedef struct {
    SVECTOR *verts;         /* 0 */
    SVECTOR *normals;       /* 4 */
    int prims_and_counts_gap[13];           /* 8..59 */
    SVECTOR bbox_min;       /* 60..67 */
    SVECTOR bbox_max;       /* 68..75 */
    short shift;            /* 76 */
} Model;

typedef struct {
    int header_padding[2];
    struct {
        Model *model;
        int pad;
    } entries[4];
} LodTable;

typedef struct {
    int pos[3];             /* 0..11 */
    int pad[2];             /* 12..19 */
    short mat[10];          /* 20..39 */
} ObjXform;

typedef struct {
    Model *model;           /* 0 (ctx+936) */
    SVECTOR *verts;         /* 4 (ctx+940) */
    SVECTOR *normals;       /* 8 (ctx+944) */
    short env_mat[10];      /* 12 (ctx+948) */
    unsigned int env_rgb3;  /* 32 (ctx+968) */
    unsigned int env_rgb4;  /* 36 (ctx+972) */
} ModelState;

typedef struct {
    int *cam_cfg;           /* 0 */
    int before_pos_shift_padding[9]; /* 4..39 */
    short pos_shift;        /* 40 */
    short mat_shift;        /* 42 */
    int cam_pos[3];         /* 44, 48, 52 */
    SVECTOR obj_cam;        /* 56 */
    short cam_mat[10];      /* 64 */
    int cam_trans[3];       /* 84, 88, 92 */
    short mv_mat[10];       /* 96 */
    int before_bbox_padding[17]; /* 116..183 */
    SVECTOR bbox[8];        /* 184..247 */
    short inv_mat[10];      /* 248..267 */
    int rel_pos[3];         /* 268, 272, 276 */
    SVECTOR rel_svec;       /* 280..287 */
    int after_rel_svec_padding[144]; /* 288..863 */
    ObjXform obj_xf;        /* 864..903 */
    unsigned int uv_clut_base; /* 904 */
    short flip_cull;        /* 908 */
    short env_shift;        /* 910 */
    unsigned int env_mask;  /* 912 */
    unsigned int env_clut_tp; /* 916 */
    short gte_off_x;        /* 920 */
    short gte_off_y;        /* 922 */
    short env_fade;         /* 924 */
    short after_env_fade_padding; /* 926 */
    unsigned int *ot;       /* 928 */
    unsigned int *pkt;      /* 932 */
    ModelState ms;          /* 936..975 */
} RenderCtx;

void gtmenu_set_mv_matrix_neg_y(RenderCtx *, short *);

int draw_car_body_3d(RenderCtx *ctx, LodTable *lod_tbl, int force_lod)
{
    RenderCtx *p1 = ctx;
    RenderCtx *p2 = ctx;
    ObjXform *xf = &ctx->obj_xf;
    ModelState *ms = &ctx->ms;
    int scale;
    int fov_scale;
    int lod;
    int approx_dist;
    int dx, dy, dz;
    int ax, ay, az, axis_dist;
    int exp;
    Model *model;
    int lzc, bits, s;
    short *cam_mat;
    short *mv_mat;
    short *env_mat;
    int clip;

    {
        int x0 = xf->pos[0];
        int y0 = xf->pos[1];
        int z0 = xf->pos[2];
        dx = x0 - ctx->cam_pos[0];
        dy = y0 - ctx->cam_pos[1];
        dz = z0 - ctx->cam_pos[2];
    }
    ctx->rel_pos[0] = dx;
    ctx->rel_pos[1] = dy;
    ctx->rel_pos[2] = dz;

    ax = dx;
    if (dx < 0) ax = -dx;
    ay = dy;
    if (dy < 0) ay = -dy;
    az = dz;
    if (dz < 0) az = -dz;
    if (ax < ay) { axis_dist = ax; ax = ay; ay = axis_dist; }
    if (ax < az) { axis_dist = ax; ax = az; az = axis_dist; }
    if (ay < az) { axis_dist = ay; ay = az; az = axis_dist; }
    axis_dist = ax + (ay >> 1);
    axis_dist += az >> 2;
    approx_dist = axis_dist;

    fov_scale = p1->cam_cfg[7] << 4;
    lod = select_model_lod(lod_tbl, p2->rel_pos, fov_scale);
    if (lod == -1) {
        return -1;
    }
    if (force_lod != 0) {
        lod = (force_lod != 1) << 1;
    }

    scale = 0x10000;
    exp = 16;
    model = lod_tbl->entries[lod].model;

    {
        int m, t;
        m = dx;
        if (dx < 0) m = -dx;
        t = dy;
        if (dy < 0) t = -dy;
        m |= t;
        t = dz;
        if (dz < 0) t = -dz;
        m |= t;
        __asm__ volatile (
            "mtc2 %1, $30\n\t"
            "nop\n\t"
            "nop\n\t"
            "mfc2 %0, $31"
            : "=r"(lzc) : "r"(m));
    }

    s = model->shift + 1;
    bits = 31 - lzc;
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
        scale = 0x10000 >> exp;
    } else if (exp < 0) {
        scale = 0x10000 << -exp;
    }

    cam_mat = p1->cam_mat;
    gte_set_rot_mat_neg_y(cam_mat);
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

    env_mat = ms->env_mat;
    gtmenu_matrix_mul(env_mat, cam_mat, xf->mat);
    mv_mat = p1->mv_mat;
    gtmenu_matrix_scale(mv_mat, env_mat, (short)scale);
    matrix_shift_right(mv_mat, mv_mat, s);
    gtmenu_set_mv_matrix_neg_y(p1, mv_mat);
    gte_load_light_matrices(p1);

    {
        register RenderCtx *ca0 __asm__("$4");
        register SVECTOR *ca1 __asm__("$5");
        register int ca2 __asm__("$6");
        register int xy0 __asm__("$2");
        register int xy1 __asm__("$3");
        register int z0 __asm__("$7");
        register int z1 __asm__("$10");
        register int x0 __asm__("$8");
        register int x1 __asm__("$9");
        int y0, y1;
        SVECTOR *b = p2->bbox;
        ca0 = p1;
        ca1 = b;
        ca2 = 8;
        __asm__ ("" : "=r"(ca0), "=r"(ca1), "=r"(ca2) : "0"(ca0), "1"(ca1), "2"(ca2));
        xy0 = *(int *)&model->bbox_min;
        xy1 = *(int *)&model->bbox_max;
        z0 = model->bbox_min.vz;
        z1 = model->bbox_max.vz;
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
        clip = frustum_test_bbox_3d(ca0, ca1, ca2);
    }

    if ((clip & 0x1f) != 0) {
        return -1;
    }

    {
        short *inv = p2->inv_mat;
        gtmenu_matrix_transpose(inv, xf->mat);
        gtmenu_matrix_scale(inv, inv, (short)-scale);
        gte_rotate_svector(&p1->obj_cam, inv, &p2->rel_svec);
    }

    if (ctx->env_mask != 0) {
        int denom;
        int q, fade, level;
        denom = fov_scale >> 8;
        denom = (int)(((long long)denom * 2560) >> 8);
        approx_dist >>= 8;
        q = (approx_dist << 12) / denom;
        fade = 4096 - ctx->env_fade;
        level = 80 - ((q * 80) >> 12);
        if (fade < 0) fade = 0;
        level = (level * fade) >> 12;
        if (level < 0) {
            level = 0;
        } else if (level >= 64) {
            level = 64;
        }
        level |= (level << 16) | (level << 8);
        ms->env_rgb3 = level | 0x26000000;
        ms->env_rgb4 = level | 0x2e000000;
        matrix_shift_right(ms->env_mat, ms->env_mat, ctx->env_shift);
        if (ctx->flip_cull == 0) {
            matrix_negate_y_row(ms->env_mat, ms->env_mat);
        }
        {
            int ox = ctx->gte_off_x;
            int oy = ctx->gte_off_y;
            __asm__ volatile ("ctc2 %0, $13" : : "r"(ox));
            __asm__ volatile ("ctc2 %0, $14" : : "r"(oy));
        }
        {
            unsigned int t0, t1;
            __asm__ volatile (
                "lw %1, 948(%2)\n\t"
                "lw %0, 952(%2)\n\t"
                "ctc2 %1, $8\n\t"
                "lw %1, 956(%2)\n\t"
                "ctc2 %0, $9\n\t"
                "lw %0, 960(%2)\n\t"
                "ctc2 %1, $10\n\t"
                "lw %1, 964(%2)\n\t"
                "ctc2 %0, $11\n\t"
                "ctc2 %1, $12"
                : "=&r"(t0), "=&r"(t1)
                : "r"(ctx));
        }
    }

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

    ms->model = model;
    ms->verts = model->verts;
    ms->normals = model->normals;
    ctx->pkt = g_gtmenu_pkt_ptr;
    if (((clip >> 16) & 0x3f) == 0) {
        model_draw_unclipped(model, ctx);
    } else {
        model_draw_clipped(model, ctx);
    }
    g_gtmenu_pkt_ptr = ctx->pkt;
    return lod;
}

void rotation_from_yxz(short *, int, int, int);
void wheel_build_matrix(void *, int);
void wheel_transform_pos(void *, int, int, int);
void draw_car_wheel(void *, int, int);

typedef struct {
    int before_wheel_pos_padding[4];
    SVECTOR pos[4];
    short front_w;
    short front_r;
    short rear_w;
    short rear_r;
} WheelSpec;

void draw_car_wheels_3d(char *ctx, WheelSpec *spec, int bank_in, int steer, int spin)
{
    SVECTOR *wp = spec->pos;
    int i;

    for (i = 0; i < 4; i++, wp++) {
        int w, r, aspect;
        int yaw, pitch, bank;
        int px, py, pz;

        if ((i & 2) == 0) {
            w = spec->front_w;
        } else {
            w = spec->rear_w;
        }
        if ((i & 2) == 0) {
            r = spec->front_r;
        } else {
            r = spec->rear_r;
        }
        aspect = (w << 12) / r;

        if ((i & 2) == 0) {
            yaw = steer;
            pitch = spin;
        } else {
            yaw = 0;
            pitch = spin;
        }
        bank = bank_in;
        if (i & 1) {
            yaw -= 1024;
            bank = -bank;
        } else {
            yaw += 1024;
        }
        rotation_from_yxz((short *)(ctx + 960), (short)yaw, (short)pitch, (short)bank);
        wheel_build_matrix(ctx, aspect);
        px = wp->vx;
        py = wp->vy;
        pz = wp->vz;
        if (i & 1) {
            px += (-w) >> 1;
        } else {
            px += w >> 1;
        }
        wheel_transform_pos(ctx, px, py, pz);
        draw_car_wheel(ctx, r << 4, 0);
    }
}
