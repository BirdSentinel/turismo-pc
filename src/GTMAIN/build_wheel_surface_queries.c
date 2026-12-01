#include "car_physics.h"

typedef struct {
    char lead_padding[12];
    short xx, xy;
    char between_axes_padding[8];
    short zx, zy;
    char tail_padding[0x6bc - 432];
} WheelCoefficients;

typedef struct {
    char lead_padding[60];
    int pos[3];
    short x0, y0, z0, after_first_axis_padding;
    short x1, y1, z1;
    char before_wheels_padding[46];
    WheelPhys wheels[4];
    WheelCoefficients coef;
    int f6bc;
    char before_sector_padding[0x764 - 0x6c0];
    short f764;
    char before_axle_speed_padding[0x78c - 0x766];
    int f78c, f790;
    char tail_padding[0xd0c - 0x794];
} WheelCar;

typedef struct {
    char header_padding[40];
    WheelCar sub;
} WheelCarSlot;

typedef struct {
    char lead_padding[8];
    short id;
    short after_id_padding;
    int x, z, y;
} WheelRay;

void build_wheel_surface_queries(WheelCarSlot *cars, int count)
{
    int i, j;

    for (i = 0; i < count; i++) {
        WheelCar *car = &cars[i].sub;
        WheelCoefficients *m = &car->coef;
        int ax, ay, bx, by, cx, cy, dx, dy;

        { int t = car->x0; t *= m->xx; if (t < 0) t += 4095; ax = t >> 12; }
        { int t = car->y0; t *= m->xx; if (t < 0) t += 4095; ay = t >> 12; }
        { int t = car->x0; t *= m->xy; if (t < 0) t += 4095; bx = t >> 12; }
        { int t = car->y0; t *= m->xy; if (t < 0) t += 4095; by = t >> 12; }
        { int t = car->x1; t *= m->zx; if (t < 0) t += 4095; cx = t >> 12; }
        { int t = car->y1; t *= m->zx; if (t < 0) t += 4095; cy = t >> 12; }
        { int t = car->x1; t *= m->zy; if (t < 0) t += 4095; dx = t >> 12; }
        { int t = car->y1; t *= m->zy; if (t < 0) t += 4095; dy = t >> 12; }

        car->wheels[0].offset_x = ax - cx;
        car->wheels[0].offset_y = ay - cy;
        car->wheels[1].offset_x = cx + ax;
        car->wheels[1].offset_y = cy + ay;
        car->wheels[2].offset_x = -dx - bx;
        car->wheels[2].offset_y = -dy - by;
        car->wheels[3].offset_x = dx - bx;
        car->wheels[3].offset_y = dy - by;
    }

    for (i = 0; i < count; i++) {
        WheelCar *car = &cars[i].sub;
        for (j = 0; j < 4; j++) {
            WheelPhys *wheel = &car->wheels[j];
            int x, y, a, b, m, d;
            long long scaled;

            switch (j) {
            case 0:
                x = car->f6bc;
                y = car->f78c;
                break;
            case 1:
                x = car->f6bc;
                y = car->f78c;
                break;
            case 2:
                x = car->f6bc;
                y = car->f790;
                break;
            case 3:
                x = car->f6bc;
                y = car->f790;
                break;
            default:
                x = 0;
                y = 0;
                break;
            }
            a = x;
            b = y;
            if (a < 0)
                a = -a;
            if (b < 0)
                b = -b;
            m = a;
            if (b < a)
                m = b;
            d = a + b - (m >> 1);
            scaled = (long long)d * 82;
            if (scaled < 0)
                scaled += 4095;
            d = scaled >> 12;
            if (d > 4096)
                d = 4096;
            wheel->ripple_amp = d;
            ((WheelRay *)0x1f800000 + j + i * 4)->x = (wheel->offset_x + car->pos[0]) << 4;
            ((WheelRay *)0x1f800000 + j + i * 4)->z = (wheel->offset_z + car->pos[2]) << 4;
            ((WheelRay *)0x1f800000 + j + i * 4)->y = (wheel->offset_y + car->pos[1]) << 4;
            ((WheelRay *)0x1f800000 + j + i * 4)->id = car->f764;
        }
    }
}
