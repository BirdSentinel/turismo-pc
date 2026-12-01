#ifndef GTMAIN_RACE_SETUP_H
#define GTMAIN_RACE_SETUP_H

/* The race setup work area from race_setup_defaults + 4, which runs on over the bytes
   car_physics_init.c and car_init.c define; physics_init_tables turns its source bytes
   into the computer drivers' per-drivetrain parameters and the players' control rates. */

/* The bytes one drivetrain's AiDriveParams are built from, in percent unless noted. */
struct AiDriveSrc {
    unsigned char brake_grip;
    unsigned char corner_speed_gain;
    unsigned char corner_speed_offset; /* 100 adds nothing */
    unsigned char steer_gain;
    unsigned char oversteer_throttle_cut;
    unsigned char oversteer_brake;
    unsigned char lookahead_rate;
    unsigned char lookahead_from;
    unsigned char lookahead_to;
    unsigned char tail_padding;
};

/* How a computer driver drives one drivetrain; car_init points the car at its row. Gains are
   4.12 fixed point; the lookahead blends from lookahead_from at rest to lookahead_to as
   lookahead_rate * speed reaches 1.0. */
struct AiDriveParams {
    short brake_grip;
    short corner_speed_gain;
    int corner_speed_offset;
    short steer_gain;
    short oversteer_throttle_cut;
    short oversteer_brake;
    short lookahead_rate;
    int lookahead_from;
    int lookahead_to;
};

/* One player's controls: throttle, brake and handbrake ramp times in 1/100 s, then the
   TCS and ABS switches. */
struct PlayerControls {
    unsigned char throttle_rise;
    unsigned char throttle_fall;
    unsigned char brake_rise;
    unsigned char brake_fall;
    unsigned char handbrake_rise;
    unsigned char handbrake_fall;
    unsigned char tcs;
    unsigned char abs;
    unsigned char tail_padding[3];
};

/* Tire temperature limits: temperatures in units of 10000 (min_temperature below zero),
   grip losses in percent. */
struct TireTemperatureTune {
    unsigned char max_temperature;
    unsigned char hot_grip_loss;
    unsigned char pit_grip_thresh;
    unsigned char min_temperature;
    unsigned char cold_grip_loss;
    unsigned char warn_temperature;
    unsigned char warn_grip_loss;
};

/* Indexed by drivetrain: FF, FR and MR, RR, AWD. The fields physics_init_tables does not
   read are read by other units through their own symbols. */
struct RaceSetupBlock {
    unsigned char gap_record_enable;
    unsigned char distance_checkpoint_enable;
    unsigned char race_assist_option;
    struct AiDriveSrc ai_drive_src[4];
    struct PlayerControls controls[2];
    unsigned char after_controls_padding[3];
    unsigned char front_tire_grip_mult[4];
    unsigned char rear_tire_grip_mult[4];
    unsigned char corner_speed_mult[4];
    unsigned char brake_grip_mult[4];
    unsigned char ai_handicap;
    unsigned char corner_speed_mult_adds; /* corner_speed_mult shifts the offset, not the speed */
    unsigned char catchup[7];
    struct TireTemperatureTune tire_temperature;
    struct AiDriveParams ai_drive[4];
};

extern struct RaceSetupBlock g_gtmain_race_setup_block;

#endif
