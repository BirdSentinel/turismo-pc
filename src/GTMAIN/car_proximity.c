void car_clear_proximity(char *a0)
{
    int i;
    *(short *)(a0 + 0x71c) = 0;
    *(int *)(a0 + 0x710) = 0;
    for (i = 0; i < 8; i++) {
        *(a0 + i + 0x714) = 0;
    }
}

#include "gt_phys_math.h"

typedef struct {
    int front;       /* 0 */
    int rear;        /* 4 */
    short halfw;     /* 8 */
    short height;    /* 10 */
} CarBodyCfg;

typedef struct {
    char before_flags_padding[58];
    unsigned char flags_3a;  /* 58 */
    char pad3b;
    int pos[3];         /* 60, 64, 68 */
    short axis_x[3];    /* 72, 74, 76 */
    short pad4e;
    short axis_y[3];    /* 80, 82, 84 */
    short axis_y_align_padding;
    char before_cfg_padding[404 - 88];
    CarBodyCfg cfg;     /* 404 */
    char before_state_padding[1689 - 404 - sizeof(CarBodyCfg)];
    signed char state;  /* 1689 */
    char pad69a[6];
    unsigned char drive_mode; /* 1696 */
    char before_vel_padding[15];
    int vel[3];         /* 1712, 1716, 1720 */
    int speed;          /* 1724 */
    char before_threat_padding[1808 - 1728];
    int threat;         /* 1808 */
    signed char zones[8]; /* 1812..1819 */
    short slipstream;   /* 1820 */
    char pad71e[1912 - 1822];
    unsigned char f778; /* 1912 */
    char before_inactive_padding[1963 - 1913];
    unsigned char f7ab; /* 1963 */
} CarProximityState;

int car_update_proximity(CarProximityState *a, CarProximityState *b)
{
    int dist;
    CarBodyCfg *ca = &a->cfg;
    CarBodyCfg *cb = &b->cfg;
    int dx, dy, dz;
    int rdx, rdy, rdz;
    int ax, ay, bx, by;
    int a_front, a_rear, b_front, b_rear;
    int a_halfw, b_halfw;
    int va[3];
    int vb[3];
    int dv[3];

    if (a->f7ab != 0) return 0;
    if (b->f7ab != 0) return 0;
    if (a->f778 == 4) return 0;
    if (b->f778 == 4) return 0;
    if ((a->flags_3a & 0x10) != (b->flags_3a & 0x10)) return 0;

    dx = a->pos[0] - b->pos[0];
    dy = a->pos[1] - b->pos[1];
    dz = a->pos[2] - b->pos[2];
    if (dx < 0) dx = -dx;
    if (dy < 0) dy = -dy;
    if (dz < 0) dz = -dz;
    if (dx < dy) {
        int t = dx;
        dx = dy;
        dy = t;
    }
    if (dx < dz) {
        int swap_dx = dx;
        dx = dz;
        dz = swap_dx;
    }
    if (dy < dz) {
        dist = dx + ((dy + dz) >> 2);
        if (dist > 0x64000) return 0;
    } else {
        dist = dx + ((dy + dz) >> 2);
        if (dist > 0x64000) return 0;
    }

    {
        int ha = ca->height;
        int hb = cb->height;
        rdz = b->pos[2] - a->pos[2];
        if (rdz < -(hb + 20480) || rdz > ha + 20480) return 0;
    }

    rdx = b->pos[0] - a->pos[0];
    rdy = b->pos[1] - a->pos[1];

    ax = FMUL32(a->axis_x[0], rdx) + FMUL32(a->axis_x[1], rdy) + FMUL32(a->axis_x[2], rdz);
    ay = FMUL32(a->axis_y[0], rdx) + FMUL32(a->axis_y[1], rdy) + FMUL32(a->axis_y[2], rdz);
    bx = -(FMUL32(b->axis_x[0], rdx) + FMUL32(b->axis_x[1], rdy) + FMUL32(b->axis_x[2], rdz));
    by = -(FMUL32(b->axis_y[0], rdx) + FMUL32(b->axis_y[1], rdy) + FMUL32(b->axis_y[2], rdz));

    a_front = ca->front;
    a_rear = ca->rear;
    a_halfw = ca->halfw;
    b_front = cb->front;
    b_rear = cb->rear;
    b_halfw = cb->halfw;

    va[0] = a->vel[0];
    va[1] = a->vel[1];
    va[2] = a->vel[2];
    vb[0] = b->vel[0];
    vb[1] = b->vel[1];
    vb[2] = b->vel[2];

    if (dist <= 0x14000) {

        dv[0] = vb[0] - va[0];
        dv[1] = vb[1] - va[1];
        dv[2] = vb[2] - va[2];

        if (ax > b_rear + a_front) {
            if (ay < -(a_halfw + b_halfw) / 2) {
                a->zones[1] = 2;
            } else if (ay > (a_halfw + b_halfw) / 2) {
                a->zones[2] = 2;
            } else {
                a->zones[0] = 2;
                if (ay > 0) {
                    a->zones[2] = 1;
                } else {
                    a->zones[1] = 1;
                }
            }
        } else if (ax < -(b_front + a_rear)) {
            if (ay < -(a_halfw + b_halfw) / 2) {
                a->zones[5] = 2;
            } else if (ay > (a_halfw + b_halfw) / 2) {
                a->zones[6] = 2;
            } else {
                a->zones[7] = 2;
                if (ay > 0) {
                    a->zones[6] = 1;
                } else {
                    a->zones[5] = 1;
                }
            }
        } else if (ay < 0) {
            a->zones[3] = 2;
            if (ax > 0) {
                a->zones[1] = 1;
            } else {
                a->zones[5] = 1;
            }
        } else {
            a->zones[4] = 2;
            if (ax > 0) {
                a->zones[2] = 1;
            } else {
                a->zones[6] = 1;
            }
        }

        if (bx > a_rear + b_front) {
            if (by < -(a_halfw + b_halfw) / 2) {
                b->zones[1] = 2;
            } else if (by > (a_halfw + b_halfw) / 2) {
                b->zones[2] = 2;
            } else {
                b->zones[0] = 2;
                if (by > 0) {
                    b->zones[2] = 1;
                } else {
                    b->zones[1] = 1;
                }
            }
        } else if (bx < -(a_front + b_rear)) {
            if (by < -(a_halfw + b_halfw) / 2) {
                b->zones[5] = 2;
            } else if (by > (a_halfw + b_halfw) / 2) {
                b->zones[6] = 2;
            } else {
                b->zones[7] = 2;
                if (by > 0) {
                    b->zones[6] = 1;
                } else {
                    b->zones[5] = 1;
                }
            }
        } else if (by < 0) {
            b->zones[3] = 2;
            if (bx > 0) {
                b->zones[1] = 1;
            } else {
                b->zones[5] = 1;
            }
        } else {
            b->zones[4] = 2;
            if (bx > 0) {
                b->zones[2] = 1;
            } else {
                b->zones[6] = 1;
            }
        }

        if (a->state != 0 || a->drive_mode != 0) {
            int gap = ax - b_rear - a_front;
            if (gap > 0 && ay > -(a_halfw + b_halfw) && ay < (a_halfw + b_halfw)) {
                int rvx = FMUL(a->axis_x[0], dv[0]) + FMUL(a->axis_x[1], dv[1]) + FMUL(a->axis_x[2], dv[2]);
                if (rvx < -40968) {
                    a->threat = 4096;
                } else if (rvx < -1138) {
                    if ((gap << 12) / (-rvx) < 12288) {
                        a->threat = 2048;
                    }
                }
                if (a->threat == 0 && gap < 4096) {
                    a->threat = 1024;
                }
            }
        }

        if (b->state != 0 || b->drive_mode != 0) {
            int gap = bx - a_rear - b_front;
            if (gap > 0 && by > -(a_halfw + b_halfw) && by < (a_halfw + b_halfw)) {
                int rvx = -(FMUL(b->axis_x[0], dv[0]) + FMUL(b->axis_x[1], dv[1]) + FMUL(b->axis_x[2], dv[2]));
                if (rvx < -40968) {
                    b->threat = 4096;
                } else if (rvx < -1138) {
                    if (-((gap << 12) / rvx) < 12288) {
                        b->threat = 2048;
                    }
                }
                if (b->threat == 0 && gap < 4096) {
                    b->threat = 1024;
                }
            }
        }
    }

    if (a->slipstream != 4096) {
        int spd = b->speed;
        if (spd > 0x1bc88 && bx < 0 && bx > -spd && by > -b_halfw && by < b_halfw) {
            a->slipstream += (int)(((long long)(bx + spd) << 12) / (long long)spd);
            if (a->slipstream > 4096) {
                a->slipstream = 4096;
            }
        }
    }

    if (b->slipstream != 4096) {
        int spd = a->speed;
        if (spd > 0x1bc88 && ax < 0 && ax > -spd && ay > -a_halfw && ay < a_halfw) {
            b->slipstream += (int)(((long long)(ax + spd) << 12) / (long long)spd);
            if (b->slipstream > 4096) {
                b->slipstream = 4096;
            }
        }
    }

    return 0;
}
