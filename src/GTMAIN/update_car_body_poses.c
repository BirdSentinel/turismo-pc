#include "car_physics.h"
#include "angle_delta.h"
extern short start_countdown_seconds;

typedef struct {
    int dt;
} BodyPoseScratch;

typedef struct {
    unsigned char before_height_padding[0x10];
    int z;
    unsigned char after_height_padding[0x44 - 0x14];
} BodyPoseWheel;

typedef struct {
    unsigned char before_dimensions_padding[0x10];
    short f10;
    short f12;
    short f14;
} BodyPoseCarConfig;

typedef struct {
    int f00;
    int dt;
    unsigned char before_yaw_lag_padding[0x20];
    short f28;
    unsigned char pad2a[0x12];
    int pos[3];
    short axis_x[4];
    short axis_y[4];
    short axis_z[4];
    int body_pos[3];
    short body_x[4];
    short body_y[4];
    short body_z[4];
    BodyPoseWheel wheel[4];
    BodyPoseCarConfig cfg;
    unsigned char pad1aa[0x68c - 0x194 - sizeof(BodyPoseCarConfig)];
    short f68c;
    short f68e;
    unsigned char before_euler_angles_padding[0x6fa - 0x690];
    short f6fa;
    short f6fc;
    short f6fe;
    unsigned char before_body_tilt_padding[0x76c - 0x700];
    short f76c;
    short f76e;
    unsigned char tail_padding[0xd0c - 0x770];
} BodyPoseCarState;

typedef struct {
    unsigned char hdr[40];
    BodyPoseCarState sub;
} BodyPoseCarSlot;

extern char g_gtmain_ai_steer_gain_index[];
extern int k_gtmain_yaw_spring_stiffness_tbl[];
extern int k_gtmain_yaw_damping_gain_tbl[];

void update_car_suspensions();
void car_update_feedback();
int wrap_angle(int);
void build_euler_basis(short *, short *, short *, int, int, int);
int atan2_long(int, int);
void car_update_local_velocities();

void update_car_body_poses(BodyPoseCarSlot *cars, int count)
{
    int i;

    if (start_countdown_seconds == 0) {
        update_car_suspensions();
    }

    for (i = 0; i < count; i++) {
        BodyPoseCarState *sub = &cars[i].sub;
        ((BodyPoseScratch *)0x1f800000)->dt = sub->dt;
        car_update_feedback(sub);
    }

    for (i = 0; i < count; i++) {
        BodyPoseCarState *sub = &cars[i].sub;
        int idx = *(unsigned char *)g_gtmain_ai_steer_gain_index;
        int diff = angle_delta(sub->f6fe, sub->f68c);
        int t1 = (diff * k_gtmain_yaw_spring_stiffness_tbl[idx]) / 4096;
        int t2 = sub->f68e;
        int a, b;

        t2 *= k_gtmain_yaw_damping_gain_tbl[idx];
        if (t2 < 0) {
            t2 += 4095;
        }
        a = t1 - (t2 >> 12);
        a *= ((BodyPoseScratch *)0x1f800000)->dt;
        if (a < 0) {
            a += 65535;
        }
        sub->f68e += a >> 16;

        b = sub->f68e;
        b *= ((BodyPoseScratch *)0x1f800000)->dt;
        if (b < 0) {
            b += 65535;
        }
        sub->f68c += b >> 16;
        sub->f68c = wrap_angle(sub->f68c);
        sub->f28 = angle_delta(sub->f6fe, sub->f68c);
    }

    for (i = 0; i < count; i++) {
        update_wheel_offsets((CarPhys *)&cars[i].sub);
    }

    for (i = 0; i < count; i++) {
        BodyPoseCarState *sub = &cars[i].sub;
        build_euler_basis(sub->axis_x, sub->axis_y, sub->axis_z, sub->f6fa, sub->f6fc, sub->f6fe);
    }

    {
        int j;
        for (j = 0; j < count; j++) {
            BodyPoseCarState *sub = &cars[j].sub;
            BodyPoseCarConfig *cfg = &sub->cfg;
            int z_l, z_r, fz, a, b;

            a = sub->wheel[2].z - sub->wheel[0].z;
            a *= cfg->f14;
            if (a < 0) {
                a += 4095;
            }
            z_l = (a >> 12) + sub->wheel[0].z;

            b = sub->wheel[3].z - sub->wheel[1].z;
            b *= cfg->f14;
            if (b < 0) {
                b += 4095;
            }
            z_r = (b >> 12) + sub->wheel[1].z;

            sub->body_pos[0] = sub->pos[0];
            sub->body_pos[1] = sub->pos[1];
            fz = sub->wheel[0].z + sub->wheel[1].z;
            sub->body_pos[2] = (z_l + z_r) / 2;

            sub->f76c = atan2_long((fz - (sub->wheel[2].z + sub->wheel[3].z)) / 2, cfg->f10);
            sub->f76e = atan2_long(z_l - z_r, cfg->f12);
            build_euler_basis(sub->body_x, sub->body_y, sub->body_z, sub->f76c, sub->f76e, sub->f6fe);
        }
    }

    car_update_local_velocities(cars, count);
}
