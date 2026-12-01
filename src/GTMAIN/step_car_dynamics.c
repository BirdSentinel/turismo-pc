typedef struct {
    int axle_ref_speed;
    int drive;
    int brake;
    int pad[4];
} CarDynamicsScratchAxle;

typedef struct {
    CarDynamicsScratchAxle axle[2];
    int rpm_copy;
    int gear_rpm;
    short sin_hdg;
    short cos_hdg;
    int inv_inertia;
    int saved_speed;
    int ref_speed;
    int drag;
} CarDynamicsScratchCar;

typedef struct {
    int dt;
    CarDynamicsScratchCar cars[6];
} CarDynamicsScratchpad;

typedef struct {
    int load;
    unsigned char before_surface_padding[0x14];
    unsigned char surface;
    unsigned char after_surface_padding[0x2b];
} CarDynamicsWheel;

typedef struct {
    unsigned char lead_padding[4];
    int dt;
    unsigned char before_heading_padding[6];
    short heading;
    unsigned char before_flags_padding[0x2a];
    unsigned char state_flags;
    unsigned char before_wheels_padding[0x5d];
    CarDynamicsWheel wheel[4];
    unsigned char before_speed_padding[0x6bc - 0x98 - sizeof(CarDynamicsWheel) * 4];
    int speed;
    int after_speed_padding;
    int axle_speed[2];
    unsigned char before_axle_flags_padding[0x2c];
    unsigned char flag[2];
    unsigned char before_collision_padding[0x8a];
    int collision_force_accum;
    unsigned char before_wall_force_padding[0x0c];
    int wall_force_front;
    int wall_force_side;
    int wall_force_rear;
} CarDynamicsBody;

typedef struct {
    unsigned char header_padding[40];
    CarDynamicsBody sub;
    unsigned char tail_padding[3380 - 40 - sizeof(CarDynamicsBody)];
} CarDynamicsSlot;

#define SPAD ((CarDynamicsScratchpad *)0x1f800000)

extern int g_gtmain_tire_temp_max;
extern int g_gtmain_surface_drag_scale_q12[];
extern short gt_sin_tbl[];
extern short gt_cos_tbl[];
struct DragCurve;
extern struct DragCurve g_gtmain_aero_drag_curve;

void car_calc_drivetrain();
void car_apply_collision_force();
int curve_eval_i32();
void car_calc_longitudinal_forces();
void car_integrate_axle_speed();
void car_store_wheel_slip();
void car_update_wheel_grip();
void car_calc_cornering_forces();
void car_calc_lateral_forces();
void car_integrate_longitudinal();
void car_update_gearbox();
void car_integrate_yaw_and_lateral();
void car_integrate_world_velocity();
void car_update_tire_wear();

void step_car_dynamics(CarDynamicsSlot *cars, int count)
{
    int i, j, k;

    for (i = 0; i < count; i++) {
        CarDynamicsBody *sub = &cars[i].sub;
        int sum_load;
        int drag_c;

        SPAD->cars[i].sin_hdg = gt_sin_tbl[cars[i].sub.heading & 0xfff];
        SPAD->cars[i].cos_hdg = gt_cos_tbl[cars[i].sub.heading & 0xfff];
        SPAD->dt = cars[i].sub.dt;
        car_calc_drivetrain(sub, i);
        cars[i].sub.wall_force_front = 0;
        cars[i].sub.wall_force_rear = 0;
        cars[i].sub.wall_force_side = 0;
        cars[i].sub.collision_force_accum = 0;
        car_apply_collision_force(sub, i);

        sum_load = 0;
        for (k = 0; k < 4; k++) {
            sum_load += ({
                long long _p = (long long)(int)sub->wheel[k].load * (long long)(int)g_gtmain_surface_drag_scale_q12[sub->wheel[k].surface];
                if (_p < 0) _p += 4095;
                (int)(_p >> 12);
            });
        }

        if (sub->speed > 0) {
            drag_c = -curve_eval_i32(&g_gtmain_aero_drag_curve, sub->speed);
        } else if (sub->speed < 0) {
            drag_c = curve_eval_i32(&g_gtmain_aero_drag_curve, -sub->speed);
        } else {
            drag_c = 0;
        }
        SPAD->cars[i].drag = ({
            long long _p = (long long)(int)drag_c * (long long)(int)sum_load;
            if (_p < 0) _p += 4095;
            (int)(_p >> 12);
        });
    }

    for (i = 0; i < count; i++) {
        CarDynamicsScratchCar *sp = &SPAD->cars[i];
        CarDynamicsBody *sub = &cars[i].sub;
        sp->saved_speed = sub->speed;
    }

    for (i = 0; i < count; i++) {
        car_calc_longitudinal_forces(&cars[i].sub, i);
    }

    for (i = 0; i < count; i++) {
        CarDynamicsBody *sub = &cars[i].sub;
        *(volatile int *)0x1f800000 = sub->dt >> 1;
        for (j = 0; j < 2; j++) {
            car_integrate_axle_speed(sub, i, j);
        }
    }

    for (i = 0; i < count; i++) {
        CarDynamicsBody *sub = &cars[i].sub;
        int j2;
        int d;
        SPAD->dt = sub->dt >> 1;
        d = 0;
        for (j2 = 0; j2 < 2; j2++) {
            if (sub->flag[j2] == 0) {
                sub->axle_speed[j2] += d;
            } else {
                if (SPAD->cars[i].axle[j2].axle_ref_speed < SPAD->cars[i].ref_speed && sub->axle_speed[j2] > SPAD->cars[i].saved_speed) {
                    sub->axle_speed[j2] = SPAD->cars[i].saved_speed;
                } else if (SPAD->cars[i].axle[j2].axle_ref_speed > SPAD->cars[i].ref_speed && sub->axle_speed[j2] < SPAD->cars[i].saved_speed) {
                    sub->axle_speed[j2] = SPAD->cars[i].saved_speed;
                }
            }
        }
    }

    for (i = 0; i < count; i++) {
        car_calc_longitudinal_forces(&cars[i].sub, i);
    }

    for (i = 0; i < count; i++) {
        CarDynamicsBody *sub = &cars[i].sub;
        SPAD->dt = sub->dt;
        car_store_wheel_slip(sub, i);
    }

    for (i = 0; i < count; i++) {
        CarDynamicsBody *sub = &cars[i].sub;
        SPAD->dt = sub->dt;
        car_update_wheel_grip(sub);
    }

    for (i = 0; i < count; i++) {
        CarDynamicsBody *sub = &cars[i].sub;
        SPAD->dt = sub->dt;
        car_calc_cornering_forces(sub);
    }

    for (i = 0; i < count; i++) {
        CarDynamicsBody *sub = &cars[i].sub;
        SPAD->dt = sub->dt;
        car_calc_lateral_forces(sub, i);
    }

    for (i = 0; i < count; i++) {
        CarDynamicsBody *sub = &cars[i].sub;
        SPAD->dt = sub->dt;
        car_integrate_longitudinal(sub, i);
    }

    for (i = 0; i < count; i++) {
        CarDynamicsBody *sub = &cars[i].sub;
        *(volatile int *)0x1f800000 = sub->dt - (sub->dt >> 1);
        for (j = 0; j < 2; j++) {
            car_integrate_axle_speed(sub, i, j);
        }
        for (j = 0; j < 2; j++) {
            if (sub->flag[j] != 0) {
                if (SPAD->cars[i].axle[j].axle_ref_speed < SPAD->cars[i].ref_speed && sub->axle_speed[j] > SPAD->cars[i].saved_speed) {
                    sub->axle_speed[j] = SPAD->cars[i].saved_speed;
                } else if (SPAD->cars[i].axle[j].axle_ref_speed > SPAD->cars[i].ref_speed && sub->axle_speed[j] < SPAD->cars[i].saved_speed) {
                    sub->axle_speed[j] = SPAD->cars[i].saved_speed;
                }
            }
        }
    }

    for (i = 0; i < count; i++) {
        CarDynamicsBody *sub = &cars[i].sub;
        SPAD->dt = sub->dt;
        car_update_gearbox(sub, i);
    }

    for (i = 0; i < count; i++) {
        CarDynamicsBody *sub = &cars[i].sub;
        SPAD->dt = sub->dt;
        car_integrate_yaw_and_lateral(sub, i);
    }

    for (i = 0; i < count; i++) {
        CarDynamicsBody *sub = &cars[i].sub;
        SPAD->dt = sub->dt;
        car_integrate_world_velocity(sub);
    }

    if (g_gtmain_tire_temp_max != 0) {
        for (i = 0; i < count; i++) {
            CarDynamicsBody *sub = &cars[i].sub;
            if ((sub->state_flags & 0x10) == 0) {
                SPAD->dt = sub->dt;
                car_update_tire_wear(sub);
            }
        }
    }
}
