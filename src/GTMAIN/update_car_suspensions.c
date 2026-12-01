#include "angle_delta.h"
#include "gt_phys_math.h"
#include "car_physics.h"

typedef struct {
    int inv_scale;   /* +4 */
    int air_count;   /* +8 */
    int susp_len[4]; /* +12..+27 */
    int spring_f[4]; /* +28..+43 */
    int damper_f[4]; /* +44..+59 */
} SpadCar;           /* 56 bytes */

typedef struct {
    int dt;
    SpadCar car[6];
} SpadSusp;

#define SPAD ((SpadSusp *)0x1f800000)

typedef struct {
    int count;
} LineHdr;

typedef struct {
    int pad[2];
    LineHdr *lines[8];
} CourseLineTbl;

extern CourseLineTbl *g_gtmain_course_line_tbl_ptr;

int pit_jack_lift_height(int, int *);
void build_euler_basis(short *, short *, short *, int, int, int);
int atan2_long(int, int);
int dot_long_short(int *, short *);


void update_car_suspensions(CarSlot *cars, int count)
{
    int i;
    int lim1[4];
    int mode;

    /* Loop 1: initial wheel suspension compression & ground mask */
    for (i = 0; i < count; i++) {
        CarPhys *car = &cars[i].phys;
        CarCfg *cfg = &car->cfg;
        if (car->state != 4) {
            int inv_s;
            int k, j;
            int mask;
            int bit;
            int pz;

            SPAD->car[i].inv_scale = (car->f80 << 12) / car->axis_z[2];
            inv_s = SPAD->car[i].inv_scale;
            {
                int rh0 = cfg->tire_radius[0];
                lim1[0] = lim1[1] = cfg->susp_f.ride_offset - rh0;
            }
            {
                int rh1 = cfg->tire_radius[1];
                lim1[2] = lim1[3] = cfg->susp_r.ride_offset - rh1;
            }
            pz = car->pos[2];
            for (k = 0; k < 4; k++) {
                WheelPhys *w = &car->w[k];
                int d = pz + w->offset_z - w->ground_height - w->ripple_height;
                SPAD->car[i].susp_len[k] = FMUL32(d, inv_s) + lim1[k];
            }
            mask = 0;
            bit = 1;
            lim1[0] = lim1[1] = cfg->susp_f.min_comp;
            lim1[2] = lim1[3] = cfg->susp_r.min_comp;
            for (j = 0; j < 4; j++) {
                if (SPAD->car[i].susp_len[j] < lim1[j]) {
                    mask |= bit;
                }
                bit <<= 1;
            }
            car->ground_mask = mask;
        }
    }

    /* Loop 2: per-wheel suspension force solver */
    for (i = 0; i < count; i++) {
        CarPhys *car = &cars[i].phys;
        if (car->state != 4) {
            int k;
            lim1[0] = lim1[1] = (int)&car->cfg.susp_f;
            lim1[2] = lim1[3] = (int)&car->cfg.susp_r;
            SPAD->car[i].air_count = 0;
            for (k = 0; k < 4; k++) {
                solve_wheel_suspension(car, &car->w[k], SPAD->car[i].susp_len[k], (SuspSpec *)lim1[k], &SPAD->car[i].air_count);
            }
        }
    }

    /* Loop 3: anti-roll bars, aero/weight transfer, spring & damper forces */
    for (i = 0; i < count; i++) {
        CarPhys *car = &cars[i].phys;
        CarCfg *cfg = &car->cfg;
        if (car->state != 4) {
            int diff_f = car->w[0].comp - car->w[1].comp;
            int diff_r;
            int arb_f, arb_r;
            int lat_f, lon_f;
            SuspSpec *sf = &cfg->susp_f;
            SuspSpec *sr;
            int k;

            if (diff_f >= 0) {
                diff_f = FMUL32(diff_f, diff_f);
            } else {
                diff_f = -FMUL32(diff_f, diff_f);
            }
            arb_f = FMUL(diff_f, sf->arb_k);

            diff_r = car->w[2].comp;
            diff_r -= car->w[3].comp;
            sr = &cfg->susp_r;
            if (diff_r >= 0) {
                diff_r = FMUL32(diff_r, diff_r);
            } else {
                diff_r = -FMUL32(diff_r, diff_r);
            }
            arb_r = FMUL(diff_r, sr->arb_k);

            { int c1e = cfg->c1e; lat_f = FMUL32(c1e, -car->f788); }
            {
                int f794 = car->f794;
                lon_f = FMUL32(cfg->c20, car->f79c - f794);
            }

            SPAD->car[i].spring_f[0] = car->w[0].spring_f - arb_f - (car->downforce_f / 2) + lon_f + lat_f;
            SPAD->car[i].spring_f[1] = arb_f + car->w[1].spring_f - (car->downforce_f / 2) + lon_f - lat_f;
            SPAD->car[i].spring_f[2] = car->w[2].spring_f - arb_r - (car->downforce_r / 2) - lon_f + lat_f;
            SPAD->car[i].spring_f[3] = arb_r + car->w[3].spring_f - (car->downforce_r / 2) - lon_f - lat_f;
            for (k = 0; k < 4; k++) {
                SPAD->car[i].damper_f[k] = car->w[k].damper_f;
            }
        }
    }

    /* Loop 4: integrate pitch, roll, yaw, vertical velocity & orientation */
    for (i = 0; i < count; i++) {
        CarPhys *car = &cars[i].phys;
        CarCfg *cfg = &car->cfg;
        if (car->state != 4) {
            if (car->timer_0c >= 2) {
                int h = pit_jack_lift_height(car->timer_0c, &mode);
                if (car_apply_body_height_floor(car, h) != 0) {
                    if (mode == 2) {
                        int off = car->f69f * 40;
                        int target = *(int *)((char *)g_gtmain_course_line_tbl_ptr->lines[4] + off + 40);
                        int dy = angle_delta(target, car->yaw);
                        if (dy != 0) {
                            int step = (SPAD->dt * 341) / 65536;
                            if (step < dy) {
                                car->yaw += step;
                            } else if (dy < -step) {
                                car->yaw -= step;
                            } else {
                                car->yaw = target;
                            }
                        }
                    }
                    build_euler_basis(car->axis_x, car->axis_y, car->axis_z, car->pitch, car->roll, car->yaw);
                    continue;
                }
            }
            {
                int nv;
                int dv_s, dv_d, old_vz;
                int k;

                SPAD->dt = car->dt;

                car->pitch_vel += FMUL32_16(
                    FMUL32(SPAD->car[i].spring_f[0] + SPAD->car[i].spring_f[1], cfg->c64) -
                    FMUL32(SPAD->car[i].spring_f[2] + SPAD->car[i].spring_f[3], cfg->c68),
                    SPAD->dt);

                nv = FMUL32_16(
                    FMUL32(SPAD->car[i].damper_f[0] + SPAD->car[i].damper_f[1], cfg->c64) -
                    FMUL32(SPAD->car[i].damper_f[2] + SPAD->car[i].damper_f[3], cfg->c68),
                    SPAD->dt) + car->pitch_vel;
                if ((car->pitch_vel > 0 && nv < 0) || (car->pitch_vel < 0 && nv > 0)) {
                    car->pitch_vel = 0;
                } else {
                    car->pitch_vel = nv;
                }
                car->pitch += FMUL32_16(car->pitch_vel, SPAD->dt);
                if (car->pitch < -512) {
                    car->pitch = -512;
                    car->pitch_vel = 0;
                } else if (car->pitch > 512) {
                    car->pitch = 512;
                    car->pitch_vel = 0;
                }

                car->roll_vel += FMUL32_16(
                    FMUL32(SPAD->car[i].spring_f[0] - SPAD->car[i].spring_f[1], cfg->c6c) +
                    FMUL32(SPAD->car[i].spring_f[2] - SPAD->car[i].spring_f[3], cfg->c70),
                    SPAD->dt);

                nv = FMUL32_16(
                    FMUL32(SPAD->car[i].damper_f[0] - SPAD->car[i].damper_f[1], cfg->c64) +
                    FMUL32(SPAD->car[i].damper_f[2] - SPAD->car[i].damper_f[3], cfg->c68),
                    SPAD->dt) + car->roll_vel;
                if ((car->roll_vel > 0 && nv < 0) || (car->roll_vel < 0 && nv > 0)) {
                    car->roll_vel = 0;
                } else {
                    car->roll_vel = nv;
                }
                car->roll += FMUL32_16(car->roll_vel, SPAD->dt);
                if (car->roll < -512) {
                    car->roll = -512;
                    car->roll_vel = 0;
                } else if (car->roll > 512) {
                    car->roll = 512;
                    car->roll_vel = 0;
                }

                /* airborne flag */
                if (car->airborne == 0) {
                    if (SPAD->car[i].air_count == 4) {
                        car->airborne = 1;
                    }
                } else {
                    if (SPAD->car[i].air_count < 4) {
                        car->airborne = 0;
                    }
                }

                build_euler_basis(car->axis_x, car->axis_y, car->axis_z, car->pitch, car->roll, car->yaw);

                /* heave / vertical impulse */
                dv_s = FMUL32_16(
                    FMUL(SPAD->car[i].spring_f[0] + SPAD->car[i].spring_f[1] + SPAD->car[i].spring_f[2] + SPAD->car[i].spring_f[3], cfg->c30),
                    SPAD->dt);
                for (k = 0; k < 3; k++) {
                    car->vel[k] += FMUL32(car->axis_z[k], dv_s);
                }
                old_vz = (car->vel[2] -= FMUL32_16(SPAD->dt, 40141));

                dv_d = FMUL32_16(
                    FMUL(SPAD->car[i].damper_f[0] + SPAD->car[i].damper_f[1] + SPAD->car[i].damper_f[2] + SPAD->car[i].damper_f[3], cfg->c30),
                    SPAD->dt);
                for (k = 0; k < 3; k++) {
                    car->vel[k] += FMUL32(car->axis_z[k], dv_d);
                }
                if ((car->vel[2] > 0 && old_vz < 0) || (car->vel[2] < 0 && old_vz > 0)) {
                    car->vel[2] = 0;
                }
            }
        }
    }

    /* Loop 5: wheel bottom-out geometry & vertical velocity clamp */
    {
        int lim2[4];
        for (i = 0; i < count; i++) {
            int *lp = lim2;
            CarPhys *car = &cars[i].phys;
            CarCfg *cfg = &cars[i].phys.cfg;
            if (car->state != 4 && car->ground_mask != 0) {
                CarCfg *c2 = &car->cfg;
                int xf, xr, yf, yr;
                int t1, t2, t3, t4;
                int inv_s;
                unsigned char mask;
                int bit;
                int k;
                int pz;
                int dot1, dot2, vz_lim;

                t1 = car->axis_x[2]; t1 *= c2->c0c; if (t1 < 0) t1 += 4095; xf = t1 >> 12;
                t2 = car->axis_x[2]; t2 *= c2->c0e; if (t2 < 0) t2 += 4095; xr = t2 >> 12;
                t3 = car->axis_y[2]; t3 *= c2->c18; if (t3 < 0) t3 += 4095; yf = t3 >> 12;
                t4 = car->axis_y[2]; t4 *= c2->c1a; if (t4 < 0) t4 += 4095; yr = t4 >> 12;

                car->w[0].offset_z = xf - yf;
                car->w[1].offset_z = yf + xf;
                car->w[2].offset_z = -yr - xr;
                car->w[3].offset_z = yr - xr;

                inv_s = SPAD->car[i].inv_scale;
                {
                    int rh0 = cfg->tire_radius[0];
                    lim2[0] = lim2[1] = cfg->susp_f.ride_offset - rh0;
                }
                {
                    int rh1 = cfg->tire_radius[1];
                    lim2[2] = lim2[3] = cfg->susp_r.ride_offset - rh1;
                }
                pz = car->pos[2];
                for (k = 0; k < 4; k++) {
                    WheelPhys *w = &car->w[k];
                    int d = pz + w->offset_z - w->ground_height - w->ripple_height;
                    SPAD->car[i].susp_len[k] = FMUL32(d, inv_s) + lp[k];
                }
                mask = car->ground_mask << 4;
                bit = 1;
                lim2[0] = lim2[1] = cfg->susp_f.min_comp;
                lim2[2] = lim2[3] = cfg->susp_r.min_comp;
                for (k = 0; k < 4; k++) {
                    if (SPAD->car[i].susp_len[k] < lp[k]) {
                        mask |= bit;
                    }
                    bit <<= 1;
                }
                car->ground_mask = mask;
                if ((mask & 0xf) != 0) {
                    short d0, d1, d2, d3;
                    short avg_f, avg_r;
                    short side_l, side_r;
                    short dz = 0;

                    d0 = cfg->susp_f.min_comp - SPAD->car[i].susp_len[0];
                    if (d0 < 0) d0 = 0;
                    d1 = cfg->susp_f.min_comp - SPAD->car[i].susp_len[1];
                    if (d1 < 0) d1 = 0;
                    d2 = cfg->susp_r.min_comp - SPAD->car[i].susp_len[2];
                    if (d2 < 0) d2 = 0;
                    d3 = cfg->susp_r.min_comp - SPAD->car[i].susp_len[3];
                    if (d3 < 0) d3 = 0;

                    avg_f = (d0 + d1) / 2;
                    avg_r = (d2 + d3) / 2;
                    side_l = d0 + FMUL32(d2 - d0, cfg->c14);
                    side_r = d1 + FMUL32(d3 - d1, cfg->c14);

                    if (side_l != 0 || side_r != 0) {
                        if (side_l > side_r) {
                            car->roll += atan2_long(side_l - side_r, cfg->c12);
                            dz = side_r / 2;
                        } else if (side_l < side_r) {
                            car->roll += atan2_long(side_l - side_r, cfg->c12);
                            dz = side_l / 2;
                        } else {
                            dz = side_l / 2;
                        }
                    }
                    if (avg_f != 0 || avg_r != 0) {
                        short dz2;
                        if (avg_f > avg_r) {
                            car->pitch += atan2_long(avg_f - avg_r, cfg->c10);
                            dz2 = avg_r / 2;
                        } else if (avg_f < avg_r) {
                            car->pitch += atan2_long(avg_f - avg_r, cfg->c10);
                            dz2 = avg_f / 2;
                        } else {
                            dz2 = avg_f / 2;
                        }
                        dz += dz2;
                    }
                    car->pos[2] += dz;
                }
                dot1 = dot_long_short(car->vel, car->vec_a);
                dot2 = dot_long_short(car->vel, car->vec_b);
                vz_lim = FMUL32(dot1, car->vec_a[2]) + FMUL32(dot2, car->vec_b[2]);
                if (vz_lim > 0) {
                    vz_lim = 0;
                }
                if (car->vel[2] < vz_lim) {
                    car->vel[2] = vz_lim;
                }
            }
        }
    }
}
