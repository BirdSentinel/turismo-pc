#include "link_area.h"

/* origin: x in the low half, y in the high half; the coordinates are relative to it */
int link_area_hit(struct LinkArea *area, int origin, int x, int y)
{
    unsigned int shape;
    int hit;
    int left;
    int top;
    int py;
    int dx;
    int dy;
    unsigned short radius;

    shape = area->shape;
    hit = 0;
    switch (shape) {
    case AREA_RECT:
        left = origin & 0xffff;
        x = (short)x;
        if (x >= left + area->coords.u[0] && x < left + area->coords.u[2]) {
            py = (short)y;
            top = (unsigned int)origin >> 16;
            if (py >= top + area->coords.u[1] && py < top + area->coords.u[3]) {
                goto hit;
            }
        }
        break;
    case AREA_CIRCLE:
        dx = x - (origin + area->coords.u[2]) << 16 >> 16;
        dy = (int)((y - (((unsigned int)origin >> 16) + area->coords.u[3])) << 16) >> 16;
        radius = area->coords.u[0];
        if (radius * radius >= dx * dx + dy * dy) {
        hit:
            hit = 1;
        }
        break;
    case 3: default:
        break;
    }
    return hit;
}
