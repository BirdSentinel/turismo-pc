#include <sys/types.h>
#include <libgte.h>
#include "camera_setup.h"
#include "vector_math.h"
#include "car_pose.h"

extern char k_gtmain_view_identity_matrix[];
void set_camera(int, int);
void set_depth_cue(int, int, int, int);
int car_body_render(void *, void *, int);

typedef struct {
    short x0, y0, w, h;
    short cx, cy, z, s1, s2;
    short before_pos_padding[51];
    int pos[3];
    int after_pos_padding[2];
    short rot[10];
    unsigned int cam_mat[5];
    int tail_padding;
} CamCfg3C6;

typedef struct {
    int pos[3];
    int pad[2];
    short mat[10];
} ObjXform3C6;

typedef struct {
    int before_ofx_padding[6];
    int ofx, ofy;
    unsigned short h;
    char before_obj_xform_padding[830];
    ObjXform3C6 obj_xf;
    unsigned int uv_clut_base;
    short flip_cull, env_shift;
    unsigned int env_mask, env_clut_tp;
    short gte_off_x, gte_off_y, env_fade;
    short pad39e;
    unsigned int *ot;
} ScratchCtx3C6;

void render_menu_model(int ot, int cx, int cy, int cam_yaw, int cam_pitch,
                   int cam_roll, int rx, int ry, int rz, int x, int y, int z,
                   int y_offset, int car, int uv_tpage, unsigned short uv_clut,
                   int env_tpage, unsigned short env_clut, int depth,
                   int gte_x, int gte_y)
{
    CamCfg3C6 cfg;
    CamCfg3C6 *cfgp = &cfg;
    VECTOR offset;
    ScratchCtx3C6 *sp = (ScratchCtx3C6 *)0x1f800000;
    ObjXform3C6 *obj = &sp->obj_xf;

    cfg.x0 = 0;
    cfg.y0 = 0;
    cfg.w = 320;
    cfg.h = 240;
    cfg.cx = cx;
    cfg.cy = cy;
    cfg.z = depth;
    cfg.s1 = 64;
    cfg.s2 = 64;
    camera_build_frustum(cfgp);
    camera_build_frustum(cfgp);
    transform_init((RenderPose *)cfg.pos);
    rotation_from_yxz(cfg.rot, (short)cam_pitch, (short)cam_yaw, (short)cam_roll);
    cfg.pos[0] = 0;
    cfg.pos[1] = 0xcccc;
    cfg.pos[2] = -0xc0000;
    rotate_vector_long(cfg.pos, cfg.rot, cfg.pos);
    camera_build_view_rotation(cfgp, k_gtmain_view_identity_matrix);
    set_camera((int)sp, (int)cfgp);
    set_depth_cue((int)sp, 0, 256, 0);

    {
        unsigned int h = sp->h;
        int ofx = sp->ofx;
        int ofy;
        __asm__ volatile ("ctc2 %0, $26" : : "r"(h));
        ofy = sp->ofy;
        __asm__ volatile ("ctc2 %0, $24" : : "r"(ofx));
        __asm__ volatile ("ctc2 %0, $25" : : "r"(ofy));
    }

    sp->uv_clut_base = (unsigned int)uv_clut << 16;
    sp->env_mask = 0x10000000;
    sp->env_shift = 6;
    sp->env_clut_tp = ((unsigned int)(env_tpage | 0x20) << 16) | env_clut;
    sp->env_fade = 0;
    sp->gte_off_x = gte_x;
    sp->gte_off_y = gte_y;
    transform_init((RenderPose *)&sp->obj_xf);
    rotation_from_yxz(sp->obj_xf.mat, (short)ry, (short)rx, (short)rz);
    obj->pos[0] = x;
    sp->obj_xf.pos[1] = y;
    sp->obj_xf.pos[2] = z;
    offset.vx = 0;
    offset.vy = y_offset;
    offset.vz = 0;
    rotate_vector_long((int *)&offset, sp->obj_xf.mat, (int *)&offset);
    vector_subtract(sp->obj_xf.pos, sp->obj_xf.pos, (int *)&offset);
    sp->flip_cull = 0;
    sp->ot = (unsigned int *)ot;
    car_body_render(sp, (char *)car + 60, 1);
}
