#include "vector_math.h"

struct ImageEntry {
    unsigned short location;
    unsigned char reserved[6];
    unsigned char data[68];
};

struct RenderCtx;
struct ShadowMesh;
struct RenderInfo { int pad[6]; int scale; };
struct Position { int x, y, z; };
struct RenderPlacement {
    struct Position pos;
    int rest[7];
};
struct RenderAssets {
    char pad[0x38];
    struct ShadowMesh *shadow;
    int models[1];
};
struct RenderWheel {
    struct Position pos;
    short x, y, z, pad;
    short scale, angle;
};
struct RenderAngle {
    char before_angle_padding[0x22];
    short angle;
    char after_angle_padding[0x20];
};
struct CarRenderInput {
    char before_image_padding[0x10];
    short image;
    char before_steer_padding[0x24];
    short steer;
    char before_draw_image_padding[4];
    short drawImage;
    char pad3e[0x52];
    union {
        struct RenderAngle angles[4];
        struct { char pad[0x49]; unsigned char mode; } image;
    } visual;
    char before_heading_padding[0x438];
    short heading[2];
    char pad5dc[0x1fc];
    int progress;
    char pad7dc[12];
    struct RenderWheel wheels[4];
    char before_near_placement_padding[0x6c];
    struct RenderPlacement nearPlacement;
    struct RenderPlacement farPlacement;
    char before_assets_padding[0x1c];
    struct RenderAssets *assets;
    short before_flags_padding;
    unsigned short flags;
};
struct CarRenderOutput {
    struct RenderInfo *info;
    char before_view_padding[0x28];
    struct Position view;
    char before_placement_padding[0x328];
    struct RenderPlacement placement;
    int image;
    char pad38c[0x10];
    short progress;
    char pad39e[10];
    unsigned short location, flags;
    struct Position wheel;
    char before_rotation_padding[8];
    short rotation[10];
};

extern struct ImageEntry g_gtmain_car_image_entries[];
extern int g_gtmain_ot_cur_prio1_overlay;
extern int g_gtmain_ot_cur_prio6_bg;
int car_body_render(struct CarRenderOutput *, void *, int);
void car_emit_clut_swap(unsigned int *, unsigned int, unsigned int);
void wheel_apply_matrix(struct RenderCtx *, int);
void wheel_world_pos(struct RenderCtx *, int, int, int);
void wheel_mesh_render(struct RenderCtx *, int, int);
void render_shadow_mesh(struct RenderCtx *, struct ShadowMesh *);


int draw_car_model(struct CarRenderOutput *out, struct CarRenderInput *in, int mode)
{
    int lod_dist, location, result, x, y, z, detail, i;
    struct RenderAssets *assets;

    lod_dist = (long long)in->progress * 4096 / 600000;
    if (lod_dist >= 4096)
        lod_dist = 4096;
    out->progress = lod_dist;
    assets = in->assets;
    out->placement = in->nearPlacement;
    location = g_gtmain_car_image_entries[in->image].location;
    switch (in->visual.image.mode) {
    case 1:
        break;
    case 2:
        location += 256;
        break;
    case 0:
        location += 512;
        break;
    }
    out->image = location << 16;
    result = car_body_render(out, assets->models, mode);
    if (result < 0)
        return result;
    if (in->drawImage) {
        car_emit_clut_swap((unsigned int *)g_gtmain_ot_cur_prio6_bg, location, 0x1ff0120);
        car_emit_clut_swap((unsigned int *)g_gtmain_ot_cur_prio1_overlay, location, 0x1ff0120);
    }
    {
        int vx = out->view.x, px = out->placement.pos.x;
        int vy = out->view.y, py = out->placement.pos.y;
        int vz = out->view.z, pz = out->placement.pos.z;
        x = px - vx;
        if (x < 0) x = -x;
        y = py - vy;
        if (y < 0) y = -y;
        z = pz - vz;
        if (z < 0) z = -z;
    }
    if (x < y) { lod_dist = x; x = y; y = lod_dist; }
    if (x < z) { lod_dist = x; x = z; z = lod_dist; }
    if (y < z) { lod_dist = y; y = z; z = lod_dist; }
    lod_dist = x + (y >> 1);
    x = lod_dist + (z >> 2);
    x = (long long)(x * 12) / out->info->scale;
    if (x <= 0x3fffff) {
        if (x > 0x200000) detail = 4;
        else if (x > 0x100000) detail = 3;
        else if (x > 0x80000) detail = 2;
        else detail = x > 0x40000;
        out->location = location;
        out->flags = in->flags;
        i = 0;
    loop: {
            int steering, heading, angle;
            if (!(i & 2)) {
                steering = -in->steer;
                heading = in->heading[0];
            } else {
                steering = 0;
                heading = in->heading[1];
            }
            angle = in->visual.angles[i].angle;
            if (i & 1) {
                steering -= 1024;
                angle = -angle;
            } else {
                steering += 1024;
            }
            rotation_from_yxz(out->rotation, (short)steering, heading, (short)angle);
            wheel_apply_matrix((struct RenderCtx *)out, in->wheels[i].angle);
            wheel_world_pos((struct RenderCtx *)out, in->wheels[i].x, in->wheels[i].y, in->wheels[i].z);
            in->wheels[i].pos = out->wheel;
            wheel_mesh_render((struct RenderCtx *)out, in->wheels[i].scale << 4, detail);
            i++;
        }
        if (i < 4) goto loop;
    }
    if ((unsigned int)result < 2) {
        out->placement = in->farPlacement;
        render_shadow_mesh((struct RenderCtx *)out, assets->shadow);
    }
    return result;
}
