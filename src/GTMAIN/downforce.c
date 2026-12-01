/* Aerodynamic downforce on the front and rear axles: grows with the square of speed. */
#include "car_physics.h"

void calc_downforce(CarCfg *cfg, int speed, int *front, int *rear)
{
    int v;
    int prod;
    int k_front;
    int sq;
    int f;
    int r;

    if (speed < 0) {
        v = 0 - speed;
    } else {
        v = speed;
    }
    v = v >> 5;
    prod = v * v;
    if (prod < 0) {
        prod += 0xfff;
    }
    k_front = cfg->downforce_k_f;
    sq = prod >> 0xc;
    f = sq * k_front;
    if (f < 0) {
        f += 0xfff;
    }
    *front = f >> 0xc;
    r = sq * cfg->downforce_k_r;
    if (r < 0) {
        r += 0xfff;
    }
    *rear = r >> 0xc;
}
