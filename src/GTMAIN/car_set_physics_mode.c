/* Stores a car configuration's physics mode. */
#include "car_physics.h"

void car_set_physics_mode(CarCfg *cfg, int mode)
{
    cfg->physics_mode = mode;
}
