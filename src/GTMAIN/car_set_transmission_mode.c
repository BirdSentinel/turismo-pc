/* Stores a car's transmission setting; in states 2 and 4 it is cleared instead. */
#include "car_physics.h"

void car_set_transmission_mode(CarPhys *car, int mode)
{
    CarCfg *cfg;

    cfg = &car->cfg;
    switch (car->state) {
    case 0:
        cfg->transmission = mode;
        break;
    case 2:
    case 4:
        cfg->transmission = 0;
        break;
    }
}
