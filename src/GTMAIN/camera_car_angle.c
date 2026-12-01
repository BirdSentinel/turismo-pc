/* Race camera placed at one of six fixed angles around the followed car; angle 0 is the
 * chase camera. */
#include "race_camera.h"
#include "vector_math.h"

/* An angle's turn from the car's heading, 4096 to a turn, and its offset in the car's frame. */
typedef struct {
    unsigned short yaw;
    unsigned short pitch;
    Vec3i ofs;
} CamPreset;

extern CamPreset k_gtmain_replay_cam_presets[];
int camera_set_projection();

void camera_place_car_angle(RaceCamera *cam, int angle, int fov)
{
    short mat[12];
    Vec3i ofs;
    CarSlot *car;
    int *pos;
    int pitch, roll, car_yaw, yaw, yaw_add, dyaw, dpitch, droll;
    int view_yaw, view_pitch, view_roll;

    car = cam->car;
    camera_set_projection(cam, fov);
    pos = &cam->pos.x;
    cam->track_pos = car->track_pos;
    pitch = car->world_rot[0];
    roll = car->world_rot[2];
    yaw_add = (unsigned short)car->phys.f28;
    dyaw = k_gtmain_replay_cam_presets[angle].yaw;
    dpitch = k_gtmain_replay_cam_presets[angle].pitch;
    car_yaw = car->world_rot[1];
    droll = 0;
    switch (angle) {
    case 0:
        /* kept: the plain form compiles differently; cause not established */
        do {
            cam->chase_view_cur = 0;
            cam->in_car = 1;
            cam->proj_dist = fov;
            camera_update_chase(cam);
        } while (0);
        return;
    case 1:
    case 2:
    case 3:
        roll = 0;
        pitch = 0;
        break;
    case 4:
    case 5:
        yaw_add = 0;
        break;
    }
    /* kept: the plain form compiles differently; cause not established */
    do {
        yaw = car_yaw + yaw_add;
        view_yaw = yaw + dyaw;
        view_pitch = pitch + dpitch;
        view_roll = roll + droll;
        rotation_from_yxz(mat, (short)yaw, (short)pitch, (short)roll);
        rotation_from_yxz((short *)(pos + 5), (short)view_yaw, (short)view_pitch, (short)view_roll);
        rotate_vector_long(&ofs.x, mat, &k_gtmain_replay_cam_presets[angle].ofs.x);
    } while (0);
    pos[0] = car->world_pos[0] + ofs.x;
    pos[1] = car->world_pos[1] + ofs.y;
    pos[2] = car->world_pos[2] + ofs.z;
}

static CamPreset k_gtmain_replay_cam_presets[6] = {
    { 0, 0, { 0, 0, 0 } },
    { 2048, 0xff1d, { 0, 0x20000, 0x50000 } },
    { 125, 0, { -0x20000, 0x10000, -0x50000 } },
    { 0xff83, 0, { 0x20000, 0x10000, -0x50000 } },
    { 0, 0, { -0x18000, 0x8000, 0 } },
    { 0, 0, { 0x18000, 0x8000, 0 } },
};
