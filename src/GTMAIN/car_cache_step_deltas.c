/* Caches each car's step delta in the scratchpad: its velocity and yaw rate
 * scaled by its step time. */
#include "car_physics.h"

void car_cache_step_deltas(CarSlot *cars, int count)
{
    int i;
    for (i = 0; i < count; i++) {
        CarPhys *car = &cars[i].phys;
        /* the scratchpad's step delta {x, z, height, yaw} for car i */
        int *delta = ((int (*)[4])0x1f8000b4)[i];
        SCRATCH_STEP_TIME = car->dt;
        delta[0] = (car->vel[0] * SCRATCH_STEP_TIME) / 65536;
        delta[1] = (car->vel[1] * SCRATCH_STEP_TIME) / 65536;
        delta[2] = (car->vel[2] * SCRATCH_STEP_TIME) / 65536;
        delta[3] = (car->yaw_vel * SCRATCH_STEP_TIME) / 65536;
    }
}
