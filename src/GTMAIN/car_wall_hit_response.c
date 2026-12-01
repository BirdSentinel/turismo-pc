#include "car_physics.h"

extern int frame_rate;

void car_wall_hit_response(CarPhys *car)
{
    int nx;
    int nz;
    int dx;
    int dz;
    long long t0, t1, t2, t3;
    int px, pz;
    int lim;
    int steer;
    int side;
    int index;
    int other;
    int norm_x, norm_z;
    int gain;
    side = car->edge_side;
    index = car->hit_edge;
    nx = car->hit_nx;
    other = 1 - side;
    px = -nx;
    dx = car->edge[side][index].x - car->edge[other][index].x;
    t0 = (long long)px * dx;
    nz = car->hit_nz;
    pz = nz;
    dz = car->edge[side][index].z - car->edge[other][index].z;
    if (t0 < 0) {
        t0 += 4095;
    }
    t0 >>= 12;
    t1 = (long long)pz * dz;
    if (t1 < 0) {
        t1 += 4095;
    }
    norm_z = t1 >> 12;
    if ((int)t0 + norm_z > 0) {
        return;
    }
    t2 = (long long)nz * dx;
    if (t2 < 0) {
        t2 += 4095;
    }
    t2 >>= 12;
    t3 = (long long)nx * dz;
    if (t3 < 0) {
        t3 += 4095;
    }
    norm_z = t3 >> 12;
    norm_x = (int)t2 + norm_z;
    gain = frame_rate;
    lim = 4096 / gain;
    steer = norm_x * gain;
    steer /= 2048;
    if (steer > 64) {
        steer = 64;
    } else if (steer < -64) {
        steer = -64;
    }
    car->hit_response = (lim < norm_x || norm_x < -lim) ? steer : 0;
}
