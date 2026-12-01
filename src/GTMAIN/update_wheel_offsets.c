/* Four wheel offsets projected onto the car axes. */
#include "car_physics.h"

void update_wheel_offsets(CarPhys *car)
{
    CarCfg *cfg = &car->cfg;
    /* kept: the plain form compiles differently; cause not established */
    CarCfg *planar;
    int front_z_prod, rear_z_prod, front_side_z_prod, rear_side_z_prod;
    int front_x_prod, front_y_prod, rear_x_prod, rear_y_prod;
    int front_side_x_prod, front_side_y_prod, rear_side_x_prod, rear_side_y_prod;
    int front_z, rear_z, front_side_z, rear_side_z;
    int front_x, front_y, rear_x, rear_y;
    int front_side_x, front_side_y, rear_side_x, rear_side_y;

    front_z_prod = car->axis_x[2] * cfg->c0c;
    if (front_z_prod < 0) front_z_prod += 4095;

    rear_z_prod = car->axis_x[2] * cfg->c0e;
    front_z = front_z_prod >> 12;
    if (rear_z_prod < 0) rear_z_prod += 4095;

    front_side_z_prod = car->axis_y[2] * cfg->c18;
    rear_z = rear_z_prod >> 12;
    if (front_side_z_prod < 0) front_side_z_prod += 4095;

    rear_side_z_prod = car->axis_y[2] * cfg->c1a;
    front_side_z = front_side_z_prod >> 12;
    if (rear_side_z_prod < 0) rear_side_z_prod += 4095;

    front_x_prod = car->axis_x[0] * car->cfg.c0c;
    rear_side_z = rear_side_z_prod >> 12;
    planar = &car->cfg;

    car->w[0].offset_z = front_z - front_side_z;
    car->w[1].offset_z = front_side_z + front_z;
    car->w[2].offset_z = -rear_side_z - rear_z;
    car->w[3].offset_z = rear_side_z - rear_z;

    if (front_x_prod < 0) front_x_prod += 4095;

    front_y_prod = car->axis_x[1] * planar->c0c;
    front_x = front_x_prod >> 12;
    if (front_y_prod < 0) front_y_prod += 4095;

    rear_x_prod = car->axis_x[0] * planar->c0e;
    front_y = front_y_prod >> 12;
    if (rear_x_prod < 0) rear_x_prod += 4095;

    rear_y_prod = car->axis_x[1] * planar->c0e;
    rear_x = rear_x_prod >> 12;
    if (rear_y_prod < 0) rear_y_prod += 4095;

    front_side_x_prod = car->axis_y[0] * planar->c18;
    rear_y = rear_y_prod >> 12;
    if (front_side_x_prod < 0) front_side_x_prod += 4095;

    front_side_y_prod = car->axis_y[1] * planar->c18;
    front_side_x = front_side_x_prod >> 12;
    if (front_side_y_prod < 0) front_side_y_prod += 4095;

    rear_side_x_prod = car->axis_y[0] * planar->c1a;
    front_side_y = front_side_y_prod >> 12;
    if (rear_side_x_prod < 0) rear_side_x_prod += 4095;

    rear_side_y_prod = car->axis_y[1] * planar->c1a;
    rear_side_x = rear_side_x_prod >> 12;
    if (rear_side_y_prod < 0) rear_side_y_prod += 4095;
    rear_side_y = rear_side_y_prod >> 12;

    car->w[0].offset_x = front_x - front_side_x;
    car->w[0].offset_y = front_y - front_side_y;
    car->w[1].offset_x = front_side_x + front_x;
    car->w[1].offset_y = front_side_y + front_y;
    car->w[2].offset_x = -rear_side_x - rear_x;
    car->w[2].offset_y = -rear_side_y - rear_y;
    car->w[3].offset_x = rear_side_x - rear_x;
    car->w[3].offset_y = rear_side_y - rear_y;
}
