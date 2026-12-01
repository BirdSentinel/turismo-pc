/* A car's move over a fraction of the physics step: its velocity and yaw
   rate scaled by the fraction (4096 = the whole step) and the step time. */
#include "car_physics.h"

void car_scale_step_delta(CarPhys *car, int *delta, int factor)
{
    int x, z, height, yaw;
    int scaledX, scaledZ, scaledHeight, scaledYaw;

    x = factor * car->vel[0];
    if (x >= 0)
        scaledX = (x >> 12) * SCRATCH_STEP_TIME;
    else
        scaledX = ((x + 4095) >> 12) * SCRATCH_STEP_TIME;
    if (scaledX < 0)
        scaledX += 65535;
    delta[0] = scaledX >> 16;

    z = factor * car->vel[1];
    if (z >= 0)
        scaledZ = (z >> 12) * SCRATCH_STEP_TIME;
    else
        scaledZ = ((z + 4095) >> 12) * SCRATCH_STEP_TIME;
    if (scaledZ < 0)
        scaledZ += 65535;
    delta[1] = scaledZ >> 16;

    height = factor * car->vel[2];
    if (height >= 0)
        scaledHeight = (height >> 12) * SCRATCH_STEP_TIME;
    else
        scaledHeight = ((height + 4095) >> 12) * SCRATCH_STEP_TIME;
    if (scaledHeight < 0)
        scaledHeight += 65535;
    delta[2] = scaledHeight >> 16;

    yaw = factor * car->yaw_vel;
    if (yaw >= 0)
        scaledYaw = (yaw >> 12) * SCRATCH_STEP_TIME;
    else
        scaledYaw = ((yaw + 4095) >> 12) * SCRATCH_STEP_TIME;
    if (scaledYaw < 0)
        scaledYaw += 65535;
    delta[3] = scaledYaw >> 16;
}
