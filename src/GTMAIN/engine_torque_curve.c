/* Engine torque curve: built from the car's rpm and torque points, then sampled for the dyno chart. */

/* The car spec bytes this unit reads; rpm bytes are in hundreds of rpm except min_rpm, in tens. */
typedef struct {
    unsigned char lead_header_padding[19];
    unsigned char min_rpm;
    unsigned char after_min_rpm_gap[24];
    unsigned char engine_brake_torque;
    unsigned char pad2D[3];
    unsigned char torque_scale;
    unsigned char after_torque_scale_padding;
    unsigned char max_rpm;
    unsigned char after_max_rpm_padding;
    unsigned char curve_rpm[16];
    unsigned char after_curve_rpm_gap[18];
    unsigned char curve_points;
    unsigned char before_curve_torque_gap[231];
    unsigned short curve_torque[16];
} CarSpec;

/* curve_eval_i32 reads the head; xs are revolutions per second in q12, ys torque. */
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
} EnginePhys;

void engine_init_turbo_curve(CarSpec *, EnginePhys *, void *);
int engine_calc_boost_clamped(EnginePhys *, short, short);
int engine_calc_turbo_boost(EnginePhys *, short, short);

void engine_build_torque_curve(CarSpec *car, EnginePhys *eng, void *a2)
{
    int i;

    eng->min_rpm = car->min_rpm * 10;
    if (car->max_rpm == 0) {
        car->max_rpm = car->curve_rpm[car->curve_points - 1];
    }
    eng->max_rpm = car->max_rpm * 100;
    if (car->curve_torque[car->curve_points - 1] == 0) {
        car->curve_torque[car->curve_points - 1] = car->curve_torque[car->curve_points - 2];
    }

    for (i = 0; i < car->curve_points; i++) {
        eng->xs[i] = ((car->curve_rpm[i] * 100) << 12) / 60;
        eng->ys[i] = (((car->curve_torque[i] * 160564) / 4096) * car->torque_scale) / 10000;
    }

    eng->count = car->curve_points;
    eng->x_ptr = eng->xs;
    eng->extrap_lo = 0;
    eng->extrap_hi = 0;
    eng->y_ptr = eng->ys;

    eng->engine_brake_slope = ((long long)((car->engine_brake_torque * 160564) / 4096) << 12) / eng->xs[car->curve_points - 1];

    engine_init_turbo_curve(car, eng, a2);

    for (i = 0; i < eng->count; i++) {
        short rpm = car->curve_rpm[i] * 100;
        int clamped = engine_calc_boost_clamped(eng, rpm, rpm);
        int boost = engine_calc_turbo_boost(eng, rpm, rpm);
        int ratio = (clamped << 12) / boost;
        /* kept: indexing eng->ys[i] puts car and eng in each other's saved registers */
        register int off __asm__("$3") = i << 2;
        int *p = (int *)(off + (int)eng);
        long long prod = (long long)ratio * (long long)p[19];
        p += 19;
        if (prod < 0) {
            prod += 4095;
        }
        *p = prod >> 12;
    }
}

/* struct DynoCurve (dyno_format.h) as this unit reads it: its rpm compares are signed. */
typedef struct {
    short peak_power;
    short peak_power_rpm;
    short peak_torque;
    short peak_torque_rpm;
    short before_point_count_reserved;
    short n_points;
    short rpm[16];
    short power[16];
    short torque[16];
} SignedDynoCurve;

int curve_eval_i32(EnginePhys *, int);

void engine_sample_dyno(EnginePhys *eng, SignedDynoCurve *out)
{
    int peak_power;
    int peak_power_rpm;
    int peak_torque;
    int peak_torque_rpm;
    int i;
    int n;
    int rpm;
    int scaled_torque;
    int raw_torque;
    int raw_power;
    int torque;
    int power;
    long long product;
    int unused[2]; /* kept: nothing reads it; without it the frame is 8 bytes smaller */

    peak_power = 0;
    peak_power_rpm = 0;
    peak_torque = 0;
    i = 0;
    peak_torque_rpm = 0;
    n = eng->count;
    out->n_points = n;
    if (n > 0) {
        do {
            rpm = eng->xs[i] * 60 / 4096;
            rpm = (rpm + 50) / 100 * 100;
            out->rpm[i] = rpm;
            i++;
        } while (i < n);
    }
    rpm = out->rpm[0];
    i = 0;
    while (rpm <= eng->max_rpm) {
        raw_torque = curve_eval_i32(eng, (rpm << 12) / 60);
        torque = raw_torque * 10 / 39;
        scaled_torque = ((long long)raw_torque << 12) / 40141;
#ifdef VERSION_US
        torque = torque * 72329 / 10000; /* kgf-m to lb-ft */
#endif
        product = (long long)scaled_torque * rpm;
        if (product < 0)
            product += 4095;
#ifdef VERSION_US
        /* kept: the plain form compiles differently; cause not established */
        do {
            raw_power = product >> 12;
            power = ((long long)raw_power << 12) / 2864;
            power = power * 1000 / 1014; /* PS to hp */
            if (out->rpm[i] == rpm) {
                out->power[i] = power;
                out->torque[i] = torque;
                i++;
            }
        } while (0);
#else
        raw_power = product >> 12;
        power = ((long long)raw_power << 12) / 2864;
#ifdef VERSION_EU
        power = power * 1000 / 1014; /* PS to hp */
#endif
        if (out->rpm[i] == rpm) {
            out->power[i] = power;
            out->torque[i] = torque;
            i++;
        }
#endif
        if (peak_torque < torque) {
            peak_torque = torque;
            peak_torque_rpm = rpm;
        }
        if (peak_power < power) {
            peak_power = power;
            peak_power_rpm = rpm;
        }
        rpm += 100;
    }
    if (out != 0) {
        out->peak_power = peak_power;
        out->peak_power_rpm = peak_power_rpm;
        out->peak_torque = peak_torque;
        out->peak_torque_rpm = peak_torque_rpm;
    }
}
