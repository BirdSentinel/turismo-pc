/* Draws a course block at its lowest detail: only the light flares of its mesh. */

/* The block's mesh and the draw context, as course_block_draw.c lays them out. */
typedef struct {
    unsigned int *verts;
    unsigned int *polys;
    int after_polys_padding[8];
    void *flares;
    char pad2c[0x42 - 0x2c];
    unsigned short n_extra2;
} CourseMesh;

typedef struct {
    char before_mesh_padding[0xa4];
    CourseMesh mesh;
} CourseBlockObj;

typedef struct {
    char before_obj_padding[0x3a0];
    CourseBlockObj *obj;
    void *mesh;
    unsigned int *verts;
} CourseDrawCtx;

int draw_course_light_flares();
void setup_course_block_matrix();

void draw_course_block_lod(CourseDrawCtx *ctx, CourseBlockObj *block)
{
    ctx->obj = block;
    ctx->verts = block->mesh.verts;
    setup_course_block_matrix(ctx, block);
    draw_course_light_flares(ctx, block->mesh.flares, block->mesh.n_extra2);
}
