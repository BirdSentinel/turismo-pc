#include <sys/types.h>
#include <libgte.h>

void rotation_from_yxz(short *, int, int, int);
void wheel_apply_aspect(void *, int);
void wheel_set_world_pos(void *, int, int, int);
void wheel_mesh_render(void *, int, int);

typedef struct {
    int before_wheel_pos_padding[4];
    SVECTOR pos[4];
    short front_w;
    short front_r;
    short rear_w;
    short rear_r;
} WheelSpec;

void car_wheels_render(char *ctx, WheelSpec *spec, int bank_in, int steer, int spin)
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
        wheel_apply_aspect(ctx, aspect);
        px = wp->vx;
        py = wp->vy;
        pz = wp->vz;
        if (i & 1) {
            px += (-w) >> 1;
        } else {
            px += w >> 1;
        }
        wheel_set_world_pos(ctx, px, py, pz);
        wheel_mesh_render(ctx, r << 4, 0);
    }
}
