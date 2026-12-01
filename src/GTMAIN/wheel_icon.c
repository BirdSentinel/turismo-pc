#include "car_physics.h"

void draw_tire_temperature_bar();
void *add_tpage_prim(unsigned int *ot, unsigned short arg1);
void *add_sprite_prim(unsigned int *ot, unsigned int xy0, unsigned int uv0, unsigned int wh, unsigned int rgb0);

void draw_wheel_icon(unsigned int *ot, int x, int y, CarSlot *car)
{
    draw_tire_temperature_bar(ot, x + 1, y + 2, car->phys.w[0].temperature_index);
    draw_tire_temperature_bar(ot, x + 12, y + 2, car->phys.w[1].temperature_index);
    draw_tire_temperature_bar(ot, x + 1, y + 17, car->phys.w[2].temperature_index);
    draw_tire_temperature_bar(ot, x + 12, y + 17, car->phys.w[3].temperature_index);
    add_sprite_prim(ot, x & 0xffff | y << 16, 0x1f1a6280, 0x1a0010, 0);
    add_tpage_prim(ot, 0x206);
}
