#ifndef ENGINE_CURVE_H
#define ENGINE_CURVE_H

/* The car spec bytes the torque curve reads: rpm bytes are in hundreds of rpm except
   min_rpm, in tens; boost bytes are in tenths. */
typedef struct {
    unsigned char rpm;
    unsigned char peak;
    unsigned char spool_rate;
} CarSpecBoost;

typedef struct {
    unsigned char lead_header_padding[19];
    unsigned char min_rpm;
    unsigned char after_min_rpm_gap[24];
    unsigned char engine_brake_torque;
    unsigned char boost_limit;
    unsigned char pad2E[2];
    unsigned char torque_scale;
    unsigned char after_torque_scale_padding;
    unsigned char max_rpm;
    unsigned char after_max_rpm_padding;
    unsigned char curve_rpm[16];
    unsigned char after_curve_rpm_gap[18];
    unsigned char curve_points;
    unsigned char before_curve_torque_gap[231];
    unsigned short curve_torque[16];
    unsigned char pad15E[26];
    CarSpecBoost boost[2];
} CarSpec;

/* The torque curve and turbo boost: xs are revolutions per second in q12, ys torque.
   Each boost stage peaks at boost_rpm with boost_peak (q12) and falls off by boost_falloff
   times the square of the distance; boost_limit caps the total. */
typedef struct {
    short count;
    signed char extrap_lo;
    signed char extrap_hi;
    int *x_ptr;
    int *y_ptr;
    int xs[16];
    int ys[16];
    unsigned short max_rpm;
    unsigned short min_rpm;
    int engine_brake_slope;
    short boost_rpm[2];
    short boost_peak[2];
    int boost_spool_rate[2];
    int boost_falloff[2];
    short boost_limit;
} EngineCurve;

void init_turbo_boost_curve(CarSpec *car, EngineCurve *eng, void *extra);
void build_engine_curve(CarSpec *car, EngineCurve *eng, void *extra);

#endif
