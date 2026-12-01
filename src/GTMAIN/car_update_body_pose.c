/* Sets the car body's position and pitch/roll basis from its four wheels'
 * ground heights. */
#include "car_physics.h"

/* CarPhys as car_update_body_pose reads it: the wheels' ground heights and
 * the positions are volatile-qualified, and the third body basis row
 * (CarPhys.pad7c and f80) is named. */
typedef struct {
    unsigned char before_ground_height_padding[0x10];
    volatile int ground_height;
    unsigned char tail_padding[0x44 - 0x14];
} PoseWheel;

typedef struct {
    unsigned char lead_padding[0x3c];
    volatile int pos[3];
    short axis_x[4];
    short axis_y[4];
    short axis_z[4];
    volatile int body_pos[3];
    short body_x[4];
    short body_y[4];
    short body_z[4];
    PoseWheel w[4];
    CarCfg cfg;
    unsigned char before_euler_padding[0x6fa - 0x684];
    short pitch;
    short roll;
    short yaw;
    unsigned char before_body_angles_padding[0x76c - 0x700];
    short f76c;
    short f76e;
    unsigned char tail_padding[0xd0c - 0x770];
} PoseCar;

void build_euler_basis(short *, short *, short *, int, int, int);
int atan2_long(int, int);

void car_update_body_pose(PoseCar *car)
{
    CarCfg *cfg = &car->cfg;
    int z_l, z_r, fz, dl, dr;

    dl = (car->w[2].ground_height - car->w[0].ground_height) * cfg->c14;
    if (dl < 0) dl += 4095;
    dr = (car->w[3].ground_height - car->w[1].ground_height) * cfg->c14;
    z_l = car->w[0].ground_height + (dl >> 12);
    if (dr < 0) dr += 4095;
    z_r = dr >> 12;
    __asm__ volatile (""); /* kept: the plain form compiles differently */
    {
        int x = car->pos[0], y = car->pos[1];
        fz = car->w[0].ground_height + car->w[1].ground_height;
        car->body_pos[0] = x;
        z_r += car->w[1].ground_height;
        car->body_pos[1] = y;
    }
    car->body_pos[2] = (z_l + z_r) / 2;

    car->f76c = atan2_long((fz - (car->w[2].ground_height + car->w[3].ground_height)) / 2, cfg->c10);
    car->f76e = atan2_long(z_l - z_r, cfg->c12);
    build_euler_basis(car->body_x, car->body_y, car->body_z, car->f76c, car->f76e, car->yaw);
}
