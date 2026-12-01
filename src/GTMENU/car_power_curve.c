/* A car's torque and power curves from its spec, with the peak of each. */
#include "engine_curve.h"

/* Power is torque times rpm over 716.2, the kgf-m rpm per PS constant. */
typedef struct {
    int power[16];
    int torque[16];
    unsigned short peak_torque;
    char power_peak;
    char torque_peak;
} CarPowerCurve;

static CarPowerCurve *car_calc_power_curve(CarSpec *car, CarPowerCurve *curve, int scale)
{
    int maxPower = 0;
    int maxTorque = 0;
    int i;
    int count = car->curve_points;

    for (i = 0; i < count; i++) {
        curve->torque[i] = car->curve_torque[i] * scale / 100;
        if (maxTorque < curve->torque[i]) {
            maxTorque = curve->torque[i];
            curve->torque_peak = i;
        }
        curve->power[i] = (car->curve_torque[i] * car->curve_rpm[i] * 10) / 7162;
        if (maxPower < curve->power[i]) {
            maxPower = curve->power[i];
            curve->power_peak = i;
        }
    }
    curve->peak_torque = car->curve_torque[curve->torque_peak];
    return curve;
}
