#include "course_data.h"
#include "vector_math.h"

extern short gt_sin_tbl[];
extern short gt_cos_tbl[];
extern int g_gtmain_ot_cur_prio5_world;
extern unsigned int *g_gtmain_prim_alloc_ptr;
extern int g_gtmain_active_camera_ptr;

struct SceneView {
    char pad[134];
    unsigned short angle;
};

struct Mesh {
    int f0;
    int f4;
    char poly_counts_padding[56];
    unsigned short billboard_count;
    unsigned short flare_count;
    short min[3];
    short after_min_padding;
    short max[3];
    short after_max_padding;
    short shift;
};

struct LodLevel {
    int dist;
    struct Mesh *mesh;
};

struct Lod {
    int count;
    struct LodLevel levels[1];
};

struct ModelTable {
    int count;
    struct Lod *lods[1];
};

extern char g_gtmain_course_fog_lut[];

struct CourseObjectVec {
    int x, y, z;
};

struct SceneObject {
    short rx, ry, rz;
    short model;
    short scale[3];
    short size;
    struct CourseObjectVec pos;
};

struct ObjectList {
    int count;
    struct SceneObject objects[1];
};

struct Camera {
    char pad[28];
    int fov;
};

typedef struct Matrix {
    short m[3][3];
    short pad;
    int t[3];
} Matrix;

typedef struct DrawContext {
    struct Camera *camera;
    char before_shift_padding[36];
    short shift;
    short scaleShift;
    int eye[3];
    short localEye[4];
    Matrix light;
    Matrix draw;
    char before_box_padding[56];
    short box[8][4];
    int rel[3];
    short srel[4];
    Matrix inverse;
    char before_depth_padding[564];
    short depth;
    short sinHalf, cosHalf;
    short before_pos_padding;
    struct CourseObjectVec pos;
    char before_world_padding[8];
    short world[3][3];
    short before_mesh_padding;
    struct Mesh *mesh;
    int mesh_verts;
    char *workspace;
    int data;
    unsigned int *primitive;
    int mesh_polys;
} DrawContext;

typedef struct Mesh CourseMesh;
CourseMesh *draw_scene_mesh();
CourseMesh *draw_scene_mesh_clipped();
void *draw_billboard_polys();
void draw_object_light_flares();
void gtmain_set_mv_matrix_neg_y();
void gte_load_matrix_neg_y();
void gte_load_frustum_matrices();
unsigned int frustum_cull_points();
void gtmain_matrix_mul();
void matrix_scale_vec();
int gtmain_select_lod();
void gtmain_matrix_scale();
void gtmain_matrix_shift_right();
void gtmain_matrix_transpose();
void rotate_vector_short();


#define WRITE_CTC2(n,x) __asm__ volatile (".set noreorder\n\tctc2 %0,$" #n "\n\t.set reorder" : : "r"(x))

static void draw_course_object_list(DrawContext *ctx, void *arg)
{
    struct ObjectList *list = arg;
    struct SceneObject *obj = list->objects;
    int i = 0;
    int count = list->count;

    short *obj_mat;
    Matrix *light;
    Matrix *draw;
    short *world;
    Matrix *inverse;

    if (i < count) {
        DrawContext *r = ctx;
        obj_mat = &ctx->world[0][0];
        do {
            struct Lod *lod;
            struct Mesh *mesh;
            int dx, dy, dz;
            int magnitude, component, lzc;
            int scale;
            int n;
            int a, sh, m, minShift;
            int clip;
            int minx, miny, minz, maxx, maxy, maxz;

            light = &r->light;
            draw = &r->draw;
            world = &ctx->world[0][0];
            ctx->pos = obj->pos;
            rotation_from_yxz(obj_mat, obj->ry, obj->rx, obj->rz);
            matrix_scale_vec(obj_mat, obj_mat, obj->scale);
            {
                int x = ctx->pos.x, y = ctx->pos.y;
                int ex = ctx->eye[0], ey = ctx->eye[1];
                int size;
                struct Camera *cam;
                dx = x - ex;
                dy = y - ey;
                lod = g_gtmain_course_data_ptr->models->lods[obj->model];
                size = obj->size;
                cam = ctx->camera;
                dz = ctx->pos.z - ctx->eye[2];
                ctx->rel[0] = dx;
                ctx->rel[1] = dy;
                ctx->rel[2] = dz;
                scale = size << 4;
                n = gtmain_select_lod(lod, ctx->rel, (long long)scale * cam->fov >> 12);
            }
            if (n != -1) {
                mesh = lod->levels[n].mesh;
                __asm__ volatile ("mtc2 %0, $30" : : "r"(scale));
                __asm__ volatile ("nop");
                __asm__ volatile ("nop");
                __asm__ volatile ("mfc2 %0, $31" : "=r"(magnitude));
                a = 31 - magnitude;
                magnitude = dx;
                if (dx < 0) magnitude = -dx;
                component = dy;
                if (dy < 0) component = -dy;
                magnitude |= component;
                component = dz;
                if (dz < 0) component = -dz;
                magnitude |= component;
                __asm__ volatile ("mtc2 %0, $30" : : "r"(magnitude));
                __asm__ volatile ("nop");
                __asm__ volatile ("nop");
                __asm__ volatile ("mfc2 %0, $31" : "=r"(lzc));
                sh = mesh->shift;
                sh += a;
                sh -= 16;
                m = 31 - lzc;
                if (m < sh) m = sh;
                minShift = sh;
                sh = m - sh;
                m -= 12;
                if (m < 0) m = 0;
                dx >>= m;
                dy >>= m;
                dz >>= m;
                a -= 12;
                r->shift = m;
                r->scaleShift = sh;
                r->srel[0] = dx;
                r->srel[1] = dy;
                r->srel[2] = dz;
                ctx->depth = 20 - sh - minShift;
                if (a > 0) {
                    scale >>= a;
                } else if (a < 0) {
                    scale <<= -a;
                }
                gte_load_matrix_neg_y(light);
                __asm__ volatile ("lwc2 $0, 260(%0)" : : "r"(r));
                __asm__ volatile ("lwc2 $1, 264(%0)" : : "r"(r));
                __asm__ volatile ("nop");
                __asm__ volatile ("nop");
                __asm__ volatile ("c2 0x486012");
                __asm__ volatile ("swc2 $9, 84(%0)" : : "r"(r) : "memory");
                __asm__ volatile ("swc2 $10, 88(%0)" : : "r"(r) : "memory");
                __asm__ volatile ("swc2 $11, 92(%0)" : : "r"(r) : "memory");
                {
                    int tx, ty;
                    volatile int *tr = r->light.t;
                    tx = tr[0]; ty = tr[1]; WRITE_CTC2(5, tx);
                    tx = tr[2]; WRITE_CTC2(6, ty); WRITE_CTC2(7, tx);
                }
                gtmain_matrix_mul(draw, light, world);
                gtmain_matrix_scale(draw, draw, (short)scale);
                gtmain_matrix_shift_right(draw, draw, sh);
                gtmain_set_mv_matrix_neg_y(r, draw);
                gte_load_frustum_matrices(r);
                minx = mesh->min[0];
                miny = mesh->min[1];
                minz = mesh->min[2];
                maxx = mesh->max[0];
                maxy = mesh->max[1];
                maxz = mesh->max[2];
                r->box[0][0] = minx; r->box[0][1] = miny; r->box[0][2] = minz;
                r->box[1][0] = maxx; r->box[1][1] = miny; r->box[1][2] = minz;
                r->box[2][0] = minx; r->box[2][1] = maxy; r->box[2][2] = minz;
                r->box[3][0] = maxx; r->box[3][1] = maxy; r->box[3][2] = minz;
                r->box[4][0] = minx; r->box[4][1] = miny; r->box[4][2] = maxz;
                r->box[5][0] = maxx; r->box[5][1] = miny; r->box[5][2] = maxz;
                r->box[6][0] = minx; r->box[6][1] = maxy; r->box[6][2] = maxz;
                r->box[7][0] = maxx; r->box[7][1] = maxy; r->box[7][2] = maxz;
                clip = frustum_cull_points(r, r->box, 8);
                if ((clip & 0x1f) == 0) {
                    inverse = &r->inverse;
                    gtmain_matrix_transpose(inverse, world);
                    gtmain_matrix_scale(inverse, inverse, (short)-scale);
                    rotate_vector_short(r->localEye, inverse, r->srel);
                    {
                        volatile int *mat = (volatile int *)r->draw.m;
                        int even, odd;
                        even = mat[0]; odd = mat[1]; WRITE_CTC2(0, even);
                        even = mat[2]; WRITE_CTC2(1, odd);
                        odd = mat[3]; WRITE_CTC2(2, even);
                        even = mat[4]; WRITE_CTC2(3, odd);
                        WRITE_CTC2(4, even);
                    }
                    ctx->mesh = mesh;
                    ctx->mesh_verts = mesh->f0;
                    ctx->mesh_polys = mesh->f4;
                    if (((clip >> 16) & 0x3f) == 0) {
                        mesh = draw_scene_mesh(ctx, mesh);
                    } else {
                        mesh = draw_scene_mesh_clipped(ctx, mesh);
                    }
                    draw_object_light_flares(ctx, draw_billboard_polys(ctx, ctx->mesh_polys, mesh->billboard_count), mesh->flare_count);
                }
            }
            obj++;
        } while (++i < count);
    }
}

void draw_course_objects(void *scratch, unsigned int mask)
{
    DrawContext *ctx = scratch;
    int data = g_gtmain_ot_cur_prio5_world;
    unsigned int *primitive = g_gtmain_prim_alloc_ptr;
    struct SceneView *view = (struct SceneView *)g_gtmain_active_camera_ptr;
    int i;
    /* kept: the plain form compiles differently; cause not established */
    char unused[8];

    ctx->workspace = g_gtmain_course_fog_lut;
    ctx->data = data;
    ctx->primitive = primitive;
    ctx->sinHalf = (short)((unsigned short *)gt_sin_tbl)[view->angle & 0xfff] / 2;
    ctx->cosHalf = (short)((unsigned short *)gt_cos_tbl)[view->angle & 0xfff] / 2;
    for (i = 0; i < 32; ++i) {
        if (mask & 1)
            draw_course_object_list(ctx, g_gtmain_course_data_ptr->objects[i]);
        mask >>= 1;
    }
    draw_course_object_list(ctx, g_gtmain_course_data_ptr->objects[32]);
    g_gtmain_prim_alloc_ptr = ctx->primitive;
}
