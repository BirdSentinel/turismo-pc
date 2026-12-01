#include "car_physics.h"

extern short gt_sin_tbl[];
extern short gt_cos_tbl[];

/* Sets the car's four footprint corners, turned by its yaw about its position, in the
   corner set edge_side selects. */
void car_update_corners(CarPhys *car)
{
    int front;
    int prod;
    int sin;
    int front_sin;
    unsigned int side;
    int cos;
    CarCfg *cfg;
    int front_cos;
    int q;
    int front_x;
    int rear;
    int front_z;
    int rear_cos;
    int r;
    int rear_x;
    int width_cos;
    int rear_z;
    int width_sin;
    int wq;
    int side_x;
    unsigned int off;
    int side_z;
    int t;

    front = car->cfg.front_len;
    cfg = &car->cfg;
    prod = (unsigned short)car->yaw;
    prod &= 0xfff;
    sin = gt_sin_tbl[prod];
    front_sin = sin * front;
    side = car->edge_side;
    cos = gt_cos_tbl[prod];
    if (front_sin < 0) {
        front_sin += 0xfff;
    }
    front_cos = cos * cfg->front_len;
    q = front_sin >> 0xc;
    front_x = -q;
    if (front_cos < 0) {
        front_cos += 0xfff;
    }
    rear = cfg->rear_len;
    prod = sin * rear;
    front_z = front_cos >> 0xc;
    if (prod < 0) {
        prod += 0xfff;
    }
    rear_cos = cos * cfg->rear_len;
    r = prod >> 0xc;
    rear_x = -r;
    if (rear_cos < 0) {
        rear_cos += 0xfff;
    }
    width_cos = cfg->width;
    width_cos *= cos;
    rear_z = rear_cos >> 0xc;
    if (width_cos < 0) {
        width_cos += 0xfff;
    }
    width_sin = cfg->width;
    width_sin *= sin;
    wq = (width_cos >> 0xc) + (int)((unsigned int)width_cos >> 0x1f);
    side_x = wq >> 1;
    if (width_sin < 0) {
        width_sin += 0xfff;
    }
    off = side;
    off <<= 5;
    off = (unsigned int)car - (0U - off); /* kept: the plain form compiles differently; cause not established */
    side_z = width_sin >> 0xc;
    t = car->pos[0];
    t -= side_x;
    t += front_x;
    ((CarEdgePoint *)(off + 0x720))[0].x = t;
    t = (unsigned int)width_sin >> 0x1f;
    side_z += t;
    side_z >>= 1;
    ((CarEdgePoint *)(off + 0x720))[0].z = car->pos[1] - side_z + front_z;
    ((CarEdgePoint *)(off + 0x720))[1].x = side_x + car->pos[0] + front_x;
    ((CarEdgePoint *)(off + 0x720))[1].z = side_z + car->pos[1] + front_z;
    ((CarEdgePoint *)(off + 0x720))[2].x = car->pos[0] - side_x - rear_x;
    ((CarEdgePoint *)(off + 0x720))[2].z = car->pos[1] - side_z - rear_z;
    ((CarEdgePoint *)(off + 0x720))[3].x = side_x + car->pos[0] - rear_x;
    ((CarEdgePoint *)(off + 0x720))[3].z = side_z + car->pos[1] - rear_z;
}