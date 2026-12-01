/* Per-car physics state and suspension parameters. */
#ifndef GTMAIN_CAR_PHYSICS_H
#define GTMAIN_CAR_PHYSICS_H

#include "camera_path.h"

typedef struct {
    unsigned char grounded;
    unsigned char smoke;        /* 0x80 and above puts out a smoke particle */
    unsigned char skid_volume;
    signed char long_slip;      /* the axle's slip / 32, -128..127 */
    short comp;
    short spin_angle;           /* 0..4095 a turn */
    short offset_x;
    short offset_y;
    short offset_z;
    short w0e;
    int ground_height;
    int force_total;
    int f18;
    int f1c;
    short f20;
    short f22;
    int temperature;
    short grip;
    unsigned char heat;
    signed char temperature_index;
    unsigned char surface;
    unsigned char surface_detail;
    short ripple_amp;
    short slip;
    short w32;
    short ripple_height;
    short smoke_timer;
    int comp_vel;
    int spring_f;
    int damper_f;
} WheelPhys;

typedef struct {
    short min_comp;
    short max_comp;
    short ride_offset;
    short static_comp;
    int k_spring;
    int d_neg_speed1;
    int d_pos_speed1;
    int d_neg_force1;
    int d_pos_force1;
    int d_neg_slope1;
    int d_pos_slope1;
    int d_neg_speed2;
    int d_pos_speed2;
    int d_neg_force2;
    int d_pos_force2;
    int d_neg_slope2;
    int d_pos_slope2;
    int arb_k;
    int k_bump;
    int unsprung_mass;
    int preload;
} SuspSpec;

/* A piecewise-linear curve of count points, read by curve_eval_i32. */
typedef struct {
    unsigned short count;
    char extrap_lo;
    char extrap_hi;
    int *xs;
    int *ys;
} EngineCurve;

typedef struct {
    /* the body's footprint: lengths ahead of and behind pos, full width */
    int front_len;
    int rear_len;
    short width;
    short pad0a;
    short c0c;
    short c0e;
    short c10;
    short c12;
    short c14;
    short before_physics_mode_gap;
    short c18;
    short c1a;
    unsigned char physics_mode;
    char pad1d;
    short c1e;
    short c20;
    short c22;
    char before_mass_gap[4];
    int mass;
    int inv_mass;
    int c30;
    char before_inertia_gap[44];
    int c60;
    int c64;
    int c68;
    int c6c;
    int c70;
    EngineCurve torque_curve;
    char after_torque_curve_gap[0x100 - 0x80];
    unsigned short rev_limit;   /* rpm */
    unsigned short idle_rpm;
    char before_susp_gap[292 - 0x104];
    SuspSpec susp_f;
    SuspSpec susp_r;
    int top_speed;
    unsigned char slip_angle_curves[0x218 - 0x1c0];
    char before_front_peak_slip_gap[0x254 - 0x218];
    /* the slip at which each axle's grip curve peaks, driving (read by
     * car_apply_tcs) and braking (car_apply_abs); from car_build_tire_curves */
    short drive_peak_slip_f;
    short brake_peak_slip_f;
    char before_rear_peak_slip_gap[0x294 - 0x258];
    short drive_peak_slip_r;
    short brake_peak_slip_r;
    char before_lat_curves_gap[0x2e0 - 0x298];
    /* tyre curves per axle: lateral force against side speed, and its
     * scale against wheel slip */
    unsigned char lat_scale_curve_f[0x304 - 0x2e0];
    unsigned char lat_scale_curve_r[0x330 - 0x304];
    unsigned char lat_curve_f[0x35c - 0x330];
    unsigned char lat_curve_r[0x388 - 0x35c];
    char after_lat_curves_gap[0x418 - 0x388];
    int c418;
    short c41c;
    short c41e;
    unsigned char drivetrain;
    unsigned char transmission;
    unsigned char gear_count;
    char before_shift_rpm_gap[0x42a - 0x423];
    unsigned short max_shift_rpm;
    unsigned short gear_shift_up[6];    /* rpm to shift up from gear i + 1 */
    unsigned short gear_shift_down[6];  /* rpm to shift down from gear i + 2 */
    int c444[8];                /* indexed by gear */
    int gear_ratio[8];          /* [0] reverse */
    short tire_radius[2];       /* per axle */
    short inv_tire_radius[2];   /* per axle */
    char pad48c[4];
    int c490;
    char after_clutch_gap[4];
    short c498[2];              /* per axle */
    int c49c[8];                /* indexed by gear */
    short c4bc;
    short c4be;
    int brake_torque_f;
    int brake_torque_r;
    int handbrake_torque_r;
    int c4cc;
    char before_total_weight_gap[8];
    int total_weight;
    int c4dc;
    int rear_sprung_weight;
    int drag_k;
    int downforce_k_f;
    int downforce_k_r;
} CarCfg;

/* CarCfg's drive type, built by car_build_transmission from the car's FR,
 * FF or 4WD layout; it picks the driven axle and the wheels watched for spin. */
enum Drivetrain {
    DRIVETRAIN_REAR,            /* FR and MR */
    DRIVETRAIN_FRONT,           /* FF */
    DRIVETRAIN_4WD_FRONT,
    DRIVETRAIN_4WD,
    DRIVETRAIN_4WD_REAR
};

typedef struct {
    int x, z;
} CarEdgePoint;

/* CarPhys.drive_mode: who drives the car and toward which line. */
enum DriveMode {
    DRIVE_RACE,      /* racing: a player's car takes pad input */
    DRIVE_FINISHED,
    DRIVE_PIT_IN,
    DRIVE_PIT_STOP,
    DRIVE_PIT_OUT,
    DRIVE_MODE_5,
    DRIVE_MODE_6,
    DRIVE_STOPPED
};

typedef struct {
    unsigned char idx;
    signed char hit_response;
    unsigned short impact_peak; /* the largest impact while the hit timer runs */
    int dt;
    int inv_dt;
    unsigned short timer_0c;
    short steer_angle;
    short throttle_pedal;
    short throttle;             /* throttle_pedal after traction control */
    short f14;
    char before_gear_gap[0x20 - 0x16];
    unsigned char gear;
    unsigned char track_hit;
    short timer_22;
    short speedometer;          /* km/h, mph in North America */
    short rpm;
    short f28;
    short impact;
    int lap_start_time;
    char before_lap_gap[8];
    short lap;
    unsigned char flags_3a;
    unsigned char next_gap_point;
    /* Physics coordinates put height in the third component. */
    int pos[3];
    short axis_x[3];
    short pad4e;
    short axis_y[3];
    short axis_y_align;
    short axis_z[3];
    short pad5e;
    int body_pos[3];
    short vec_a[3];
    short vec_a_align;
    short vec_b[3];
    short pad7a;
    char pad7c[4];
    short f80;
    short before_wheels_align;
    WheelPhys w[4];
    CarCfg cfg;
    char after_cfg_gap[8];
    short f68c;
    short f68e;
    int f690;
    int f694;
    unsigned char flag_698;
    signed char state;
    signed char airborne;
    unsigned char clutch_state;
    short f69c;
    unsigned char ground_mask;
    signed char f69f;
    unsigned char drive_mode;
    signed char rank;
    unsigned char collision_flags;
    unsigned char shift_lock;
    short ai_pace_scale;
    short mass;
    short ai_speed_catchup;
    unsigned char hit_edge;
    char pad6ab;
    char *f6ac;
    int vel[3];
    int fwd_speed;
    int side_speed;
    int axle_fwd_speed[2];
    short slip_angle[2];        /* per axle, from car_calc_slip_angles */
    int front_cornering_force;
    int rear_cornering_force;
    int lat_force[2];           /* per axle, from car_calc_lateral_forces */
    int front_drive_force;
    int rear_drive_force;
    int front_resist_force;
    int f6ec;
    short slip_weight[2];       /* 0 at low speed .. 4096 */
    unsigned char ai_recovery_state;
    unsigned char next_checkpoint;
    unsigned char vibration_level; /* the pad's vibration strength, 0..255 */
    unsigned char vibration_on;
    unsigned char axle_flags[2];
    short pitch;
    short roll;
    short yaw;
    int yaw_vel;
    int pitch_vel;
    int roll_vel;
    int course_dist;
    char before_slipstream_gap[0x71c - 0x710];
    short slipstream_in;
    short slipstream;
    CarEdgePoint edge[2][4];
    int engine_speed;           /* revolutions a second, 1/4096 */
    int course_sector;
    short drag_force;
    char pad76a[2];
    short f76c;
    short f76e;
    int downforce_f;
    int downforce_r;
    unsigned char line;
    unsigned char line_seg;
    char pad77a[2];
    int f77c;
    int f780;
    int f784;
    int f788;
    int axle_side_speed[2];     /* side_speed corrected for yaw_vel at each axle */
    int f794;
    int f798;
    int f79c;
    char before_finished_gap[8];
    unsigned char finished;
    unsigned char edge_side;
    unsigned char f7aa;
    unsigned char f7ab;
    unsigned char f7ac;
    unsigned char timer_7ad;
    unsigned char f7ae;
    char pad7af;
    unsigned int travel;        /* speed and dust levels over time, saturating; nothing reads it */
    short hit_nz;
    short hit_nx;
} CarPhys;

/* What drives a car: its own pad's input, recorded into the slot's input
 * stream, or the stream played back. */
enum CarCtrl {
    CAR_CTRL_NONE = 0,          /* no input */
    CAR_CTRL_PLAYER1 = 2,
    CAR_CTRL_PLAYER2 = 3,
    CAR_CTRL_REPLAY = 5,
    CAR_CTRL_REPLAY_ONCE = 6    /* at the stream's end, clears flags bit 0 */
};

typedef struct CarSlot {
    struct CarSlot *render_next; /* the next car out from the camera, from sort_car_by_camera_distance */
    struct CarSlot *race_next;  /* the race order list, leader first */
    struct CarSlot *next;       /* the championship standings list */
    int flags;
    short entry;                /* index of the car's race entry */
    char after_entry_align[2];
    unsigned short track_pos;
    char after_track_pos_align[2];
    short ctrl_type;
    short driver; /* 0 computer, 1 and 2 the players, 3 the ghost */
    struct InputStream *input;
    unsigned int finish_time;   /* -1 until the car finishes */
    unsigned short race_place;  /* 0 for the winner */
    unsigned short champ_points;
    CarPhys phys;
    char pad_phys[0x7e8 - 40 - sizeof(CarPhys)];
    struct {
        Vec3i pos;              /* the wheel's world position */
        char pad0c[12];
    } wheel_place[4];
    char before_camera_dist_gap[0x898 - 0x848];
    unsigned int camera_dist;  /* approximate distance from the active camera */
    int camera_scale;          /* 0x80000 (0x18000 for the computer's and the ghost's cars outside
                                  replays) over camera_dist / 0x10000 + 1, at most 0x4000 */
    int camera_delta[3];       /* world_pos less the active camera's position */
    char pad8ac[4];
    short camera_visibility;
    char after_camera_visibility_align[2];
    int world_pos[3];
    unsigned short world_rot[3]; /* pitch, yaw, roll */
    char after_world_rot_gap[0x91c - 0x8c6];
    int car_index;
    struct CarSlotData *data;
    char pad_tail[3380 - 0x924];
} CarSlot;

/* The physics step time, kept in the scratchpad's first word. */
#define SCRATCH_STEP_TIME (*(int *)0x1f800000)

typedef struct {
    int f00;
    int f04;
    int f08;
    int f0c;
    int f10;
    signed char f14;
    signed char f15;
    short after_sign_align;
    short f18;
    short f1a;
} CarScratchAxle;

/* A car's working values in the scratchpad during a physics step. */
typedef struct {
    CarScratchAxle axle[2];
    int f38;
    int f3c;
    short steer_sin;            /* of the front wheels' steering angle */
    short steer_cos;
    int f44;
    int f48;
    int f4c;
    int f50;
} CarScratch;

/* The scratchpad (0x1f800000) during a physics step. */
typedef struct {
    int step_time;
    CarScratch car[6];
    int ctrl[6];                /* each car's control bytes for car_select_gear */
} PhysScratch;

#define PHYS_SCRATCH ((PhysScratch *)0x1f800000)

void car_reset_wheels(CarPhys *car);
void car_reset_tires(CarPhys *car);
int car_place(CarPhys *car, int sector, int x, int z, int sin, int cos);
void car_init(CarPhys *car, const void *spec, int sector, int x, int z,
                   int sin, int cos, int a7, int a8, int a9, int a10);
int calc_drag(CarCfg *cfg, int speed);
void calc_downforce(CarCfg *cfg, int speed, int *front, int *rear);
void update_wheel_offsets(CarPhys *car);
int car_apply_body_height_floor(CarPhys *car, int offset);
int solve_wheel_suspension(CarPhys *car, WheelPhys *wheel, int comp,
                          SuspSpec *spec, int *air_count);

#ifdef VERSION_EU
int car_select_gear(CarPhys *car, signed char *ctrl, int hold_shift);
#else
int car_select_gear(CarPhys *car, signed char *ctrl);
#endif
void update_car_physics(CarSlot *cars, int count);
void car_collision_resolve(CarSlot *cars, int count);
void car_wall_hit_response(CarPhys *car);
/* car_advance_check_wall's mode: the car's own step, the slide along a wall
 * after a hit, or a push apart from another car. */
enum { ADVANCE_STEP, ADVANCE_SLIDE, ADVANCE_PUSH };
int car_advance_check_wall(CarPhys *car, int *delta, int *out_remaining, int mode);
void update_car_collisions(CarSlot *entries, int count);

#endif
