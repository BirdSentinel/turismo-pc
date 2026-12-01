#include "gear_chart.h"

typedef struct {
    unsigned char pad_00[2];
    unsigned char num_gears;
    unsigned char pad_03[7];
    unsigned short max_shift_rpm;
    unsigned short gear_shift_up[6];
    unsigned short gear_shift_down[6];
    int total_ratio[8];
    int speed_factor[8];
} Transmission;

typedef struct {
    unsigned char pad_00[0x8c];
    unsigned short max_rpm;
} EngineCurve;


static __inline__ int mul_q12(int a, int b)
{
    long long p = (long long)a * b;
    if (p < 0) {
        p += 4095;
    }
    return (int)(p >> 12);
}

void build_gear_chart(Transmission *trans, EngineCurve *eng, GearChart *out)
{
    int n;
    int i;

    {
        unsigned char gear_count = trans->num_gears;
        out->num_gears = gear_count;
        n = gear_count;
    }
    for (i = 1; i <= n; i++) {
        unsigned short rpm;
        int spd;

        if (i == 1) {
            rpm = 1000;
        } else {
            rpm = trans->gear_shift_down[i - 2];
        }
        out->rpm_lo[i - 1] = rpm;
        spd = (int)(((long long)((rpm << 12) / 60) << 12) / trans->speed_factor[i]);
#if defined(VERSION_US)
        out->speed_lo[i - 1] = mul_q12(spd, 9164) >> 12;
#elif defined(VERSION_EU)
        out->speed_lo[i - 1] = mul_q12(spd, 14745) >> 12;
#else
        spd = mul_q12(spd, 14745) >> 12;
        out->speed_lo[i - 1] = spd;
#endif

        if (i == n) {
            rpm = eng->max_rpm;
        } else {
            rpm = trans->gear_shift_up[i - 1];
        }
        out->rpm_hi[i - 1] = rpm;
        spd = (int)(((long long)((rpm << 12) / 60) << 12) / trans->speed_factor[i]);
#if defined(VERSION_US)
        out->speed_hi[i - 1] = mul_q12(spd, 9164) >> 12;
#elif defined(VERSION_EU)
        out->speed_hi[i - 1] = mul_q12(spd, 14745) >> 12;
#else
        spd = mul_q12(spd, 14745) >> 12;
        out->speed_hi[i - 1] = spd;
#endif
    }
}
