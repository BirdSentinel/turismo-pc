/* Places a car on the course: position, heading, ground contact and suspension at rest. */
#include "car_physics.h"

struct SurfaceQuery {
    union {
        unsigned int word;
        unsigned char bytes[4];
    } surface;
    unsigned short sector;
    int pos[3];
    int height;
};

int probe_course_surface(int, int, int, void *);
int atan2_long(int, int);
int course_distance(int, int *);
void build_euler_basis(void *, void *, void *, int, int, int);
void oval_track_frame_set(void *, void *, void *);
void query_course_surface(struct SurfaceQuery *);
void car_update_corners(void *);
void car_copy_corners(void *);
void car_update_body_pose(void *);

int car_place(CarPhys *car, int sector, int x, int z, int sin, int cos)
{
    int pos[3];
    struct SurfaceQuery query;
    int h;
    int i;
    int flag;
    CarCfg *cfg;

    car->course_sector = sector;
    h = probe_course_surface(x, z, 0x64000, &car->course_sector);
    car->pos[0] = x;
    car->pos[1] = z;
    car->pos[2] = h + car->cfg.c22;
    car->pitch = 0;
    car->roll = 0;
    car->yaw = atan2_long(-sin, cos);

    pos[0] = x << 4;
    pos[1] = h << 4;
    pos[2] = z << 4;
    car->course_dist = course_distance(car->course_sector, pos);

    build_euler_basis(car->axis_x, car->axis_y, car->axis_z, car->pitch, car->roll, car->yaw);
    cfg = &car->cfg;
    if (car->state == 4) {
        oval_track_frame_set(car->pos, car->axis_x, car->axis_y);
    }
    update_wheel_offsets(car);

    flag = 0;
    for (i = 0; i < 4; i++) {
        WheelPhys *w = &car->w[i];
        query.pos[0] = (w->offset_x + car->pos[0]) << 4;
        query.pos[1] = (w->offset_z + car->pos[2]) << 4;
        query.pos[2] = (w->offset_y + car->pos[1]) << 4;
        query.sector = car->course_sector;
        query_course_surface(&query);
        if (query.height != 0x7fffffff) {
            w->ground_height = query.height >> 4;
            w->surface = query.surface.bytes[0];
            w->surface_detail = query.surface.bytes[1];
            flag += query.surface.bytes[2] & 2;
        } else {
            w->surface = 0;
            w->surface_detail = 0;
            w->ground_height = h + w->offset_z;
        }
    }

    if (flag != 0) {
        car->flags_3a |= 0x10;
    } else {
        car->flags_3a &= 0xef;
    }

    for (i = 0; i < 2; i++) {
        WheelPhys *w = &car->w[i];
        int v = cfg->c4dc / 2 + cfg->susp_f.preload;
        w->force_total = v;
        w->f18 = v;
        w->f1c = w->force_total;
        w->w0e = cfg->susp_f.ride_offset;
        w->comp = cfg->susp_f.static_comp;
    }
    for (i = 2; i < 4; i++) {
        WheelPhys *w = &car->w[i];
        int v = cfg->rear_sprung_weight / 2 + cfg->susp_r.preload;
        w->force_total = v;
        w->f18 = v;
        w->f1c = w->force_total;
        w->w0e = cfg->susp_r.ride_offset;
        w->comp = cfg->susp_r.static_comp;
    }

    car->edge_side = 1;
    car_update_corners(car);
    car_copy_corners(car);
    car_update_body_pose(car);

    car->pitch = car->f76c;
    car->roll = car->f76e;
    build_euler_basis(car->axis_x, car->axis_y, car->axis_z, car->pitch, car->roll, car->yaw);
    update_wheel_offsets(car);
    return 0;
}
