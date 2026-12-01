typedef struct {
    unsigned char pad_00[0x18];
    short gear_ratios[8];
    short final_drive;
    unsigned char num_gears;
    unsigned char flywheel_inertia;
    unsigned char pad_2c[5];
    unsigned char shift_rpm_hi;
    unsigned char pad_32[0x1f];
    unsigned char awd_type;
    unsigned char pad_52[0x0b];
    unsigned char shift_rpm_lo;
    unsigned char pad_5e[6];
    unsigned char wheel_inertia_raw[2];
    unsigned char rim_inch[2];
    unsigned char tire_width[2];
    unsigned char tire_aspect[2];
    unsigned char pad_6c[0x1e];
    unsigned char drivetrain;
    unsigned char drivetrain_drag_torque;
    unsigned char pad_8c[0x8d];
    unsigned char front_torque_split;
} CarSpec;

typedef struct {
    unsigned char drive_type;
    unsigned char pad_01;
    unsigned char num_gears;
    unsigned char rear_drive;
    int torque_split;
    unsigned short shift_down_base;
    unsigned short max_shift_rpm;
    unsigned short gear_shift_up[6];
    unsigned short gear_shift_down[6];
    int total_ratio[8];
    int speed_factor[8];
    short tire_radius[2];
    short inv_tire_radius[2];
    short tire_width_m[2];
    int inv_flywheel_inertia;
    short drivetrain_torque_scale;
    short peak_torque_limit;
    short wheel_inertia[2];
    int inv_inertia[8];
    short wheel_eff_mass[2];
} Transmission;

typedef struct {
    short count;
    unsigned char pad_02[10];
    int xs[16];
    int ys[16];
    unsigned short max_rpm;
    unsigned short min_rpm;
} EngineCurve;

int eval_engine_curve(EngineCurve *, int);

void build_transmission_spec(CarSpec *car, Transmission *trans, EngineCurve *eng, int unused)
{
    int i;
    int j;
    int k;
    int r;
    int aspect;
    int wheel_inert;
    int max_trq;

    switch (car->drivetrain) {
    case 0:
    case 3:
        trans->drive_type = 0;
        trans->rear_drive = 1;
        trans->torque_split = 0;
        break;
    case 1:
        trans->drive_type = 1;
        trans->rear_drive = 0;
        trans->torque_split = 0;
        break;
    case 2:
        switch (car->awd_type) {
        case 0:
            trans->drive_type = 2;
            trans->rear_drive = 0;
            break;
        case 1:
        case 2:
            trans->drive_type = 3;
            trans->rear_drive = 1;
            break;
        case 3:
            trans->drive_type = 4;
            trans->rear_drive = 1;
            break;
        }
        trans->torque_split = (car->front_torque_split << 12) / 100;
        break;
    }

    trans->num_gears = car->num_gears;
    for (i = 0; i <= trans->num_gears; i++) {
        trans->total_ratio[i] =
            ((long long)car->gear_ratios[i] * ((long long)car->final_drive << 12)) / 1000000;
    }

    trans->tire_width_m[0] = ((car->tire_width[0] * 10 + 5) * 4096) / 1000;
    r = (car->rim_inch[0] * 127 * 8192) / 20000;
    aspect = car->tire_aspect[0] * 5;
    trans->tire_radius[0] = r + (trans->tire_width_m[0] * aspect) / 100;

    trans->tire_width_m[1] = ((car->tire_width[1] * 10 + 5) * 4096) / 1000;
    r = (car->rim_inch[1] * 127 * 8192) / 20000;
    aspect = car->tire_aspect[1] * 5;
    trans->tire_radius[1] = r + (trans->tire_width_m[1] * aspect) / 100;

    trans->inv_tire_radius[0] = 0x1000000 / trans->tire_radius[0];
    trans->inv_tire_radius[1] = 0x1000000 / trans->tire_radius[1];

    for (j = 0; j < 2; j++) {
        int v;
        if (j == 0) {
            v = car->wheel_inertia_raw[0];
            v -= 12;
        } else {
            v = car->wheel_inertia_raw[1];
            v -= 12;
        }
        if (v <= 0) {
            v = 1;
        }
        trans->wheel_inertia[j] = v;
    }

    trans->inv_flywheel_inertia = 0x0feb0000 / (car->flywheel_inertia * 4);

    wheel_inert = 0;
    switch (trans->drive_type) {
    case 1:
    case 2:
        wheel_inert = trans->wheel_inertia[0];
        break;
    case 0:
    case 3:
    case 4:
        wheel_inert = trans->wheel_inertia[1];
        break;
    }

    for (i = 0; i <= trans->num_gears; i++) {
        long long p = (long long)(car->flywheel_inertia << 12) * trans->total_ratio[i];
        int scaled;
        int denom;
        if (p < 0) {
            p += 4095;
        }
        scaled = (int)(p >> 12);
        denom = (wheel_inert << 10) + scaled / 100;
        trans->inv_inertia[i] = (long long)0x1000000 / denom;
    }

    for (k = 0; k < 2; k++) {
        Transmission *tp = (Transmission *)((k << 1) + (int)trans);
        long long w = tp->wheel_inertia[0];
        long long sq = (long long)tp->inv_tire_radius[0] * tp->inv_tire_radius[0];
        short *dst = &tp->wheel_eff_mass[0];
        long long p;
        if (sq < 0) {
            sq += 4095;
        }
        p = w * (int)(sq >> 12);
        if (p < 0) {
            p += 4095;
        }
        *dst = (short)(p >> 12);
    }

    trans->shift_down_base = car->shift_rpm_lo * 10;
    trans->max_shift_rpm = car->shift_rpm_hi * 100;
    {
        int i2;
        max_trq = 0;
        for (i2 = 0; i2 < eng->count; i2++) {
            int trq = eval_engine_curve(eng, eng->xs[i2]);
            if (max_trq < trq) {
                max_trq = trq;
            }
        }
    }
    trans->peak_torque_limit = (max_trq * 15) / 10;
    trans->drivetrain_torque_scale = (car->drivetrain_drag_torque * 160564) / 4096;

    for (i = 0; i <= trans->num_gears; i++) {
        switch (trans->drive_type) {
        case 0:
        case 3:
        case 4:
            trans->speed_factor[i] =
                ((long long)trans->total_ratio[i] << 12) / ((trans->tire_radius[1] * 25736) / 4096);
            break;
        case 1:
        case 2:
            trans->speed_factor[i] =
                ((long long)trans->total_ratio[i] << 12) / ((trans->tire_radius[0] * 25736) / 4096);
            break;
        }
    }

    if (eng->min_rpm >= trans->shift_down_base - 500) {
        trans->shift_down_base = eng->min_rpm + 500;
    }
    if (trans->max_shift_rpm >= eng->max_rpm - 500) {
        trans->max_shift_rpm = eng->max_rpm - 500;
    }

    for (i = 1; i < trans->num_gears; i++) {
        long long p;
        int rpm;

        trans->gear_shift_up[i - 1] = trans->max_shift_rpm;
        p = (long long)((trans->max_shift_rpm << 12) / 60) *
            (int)(((long long)trans->total_ratio[i + 1] << 12) / trans->total_ratio[i]);
        if (p < 0) {
            p += 4095;
        }
        rpm = ((int)(p >> 12) * 60) / 4096;
        if (trans->shift_down_base + 1000 < rpm) {
            trans->gear_shift_down[i - 1] = rpm - 500;
        } else {
            trans->gear_shift_down[i - 1] = trans->shift_down_base + 500;
        }
    }
}
