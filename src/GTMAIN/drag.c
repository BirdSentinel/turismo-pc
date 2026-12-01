/* Aerodynamic drag: grows with the square of speed and opposes its sign. */
#include "car_physics.h"

int calc_drag(CarCfg *cfg, int speed)
{
    int mag;
    int v;
    int prod;
    int sq;
    int fwd;
    int drag;
    int back;

    if (speed < 0) {
        mag = 0 - speed;
    } else {
        mag = speed;
    }
    v = mag >> 5;
    prod = v * v;
    if (prod < 0) {
        prod += 0xfff;
    }
    sq = prod >> 0xc;
    if (speed >= 0) {
        fwd = sq * cfg->drag_k;
        if (fwd < 0) {
            fwd += 0xfff;
        }
        drag = 0 - (fwd >> 0xc);
    } else {
        back = sq * cfg->drag_k;
        if (back < 0) {
            back += 0xfff;
        }
        drag = back >> 0xc;
    }
    return drag;
}
