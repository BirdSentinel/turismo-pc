#include "car_physics.h"
#include "gt_phys_math.h"

typedef struct {
    int vec[3];
    int vec_align_padding;
    short disp[3];
    short disp_align_padding;
    short norm[3];
    short norm_align_padding;
} CollWork;

typedef struct {
    char pad[0xb4];
    int a[4];
    int b[4];
} ScratchPad;

#define SPAD ((ScratchPad *)0x1f800000)

extern short g_gtmain_coll_toi_frac[6][5];
extern unsigned char g_gtmain_coll_contact_edge[6][5];
extern unsigned char g_gtmain_coll_contact_face[6][5];
extern int g_gtmain_phys_dt_fixed;

void car_collision_resolve(CarSlot *cars, int count)
{
    int i, j, k;
    CarPhys *carA;
    CarPhys *carB;
    CollWork work;
    int outA, outB;

    for (i = 0; i < count; i++) {
        for (j = 0; j < i; j++) {
            short t1 = g_gtmain_coll_toi_frac[i][j];
            short t2 = g_gtmain_coll_toi_frac[j][i - 1];
            short t;
            int edge;
            int face;
            int imp_mag;
            short wA, wB;

            if (t1 == 4096 && t2 == 4096) {
                continue;
            }
            t = t2;
            if (t1 <= t2) {
                carA = &cars[i].phys;
                carB = &cars[j].phys;
                edge = (signed char)g_gtmain_coll_contact_edge[i][j];
                face = (signed char)g_gtmain_coll_contact_face[i][j];
                t = t1;
            } else {
                carA = &cars[j].phys;
                carB = &cars[i].phys;
                edge = (signed char)g_gtmain_coll_contact_edge[j][i - 1];
                face = (signed char)g_gtmain_coll_contact_face[j][i - 1];
            }
            {
                short pen = 4096 - t;

                switch (face) {
                case 0:
                    for (k = 0; k < 3; k++) {
                        work.norm[k] = carA->axis_x[k];
                    }
                    break;
                case 1:
                    for (k = 0; k < 3; k++) {
                        work.norm[k] = -carA->axis_x[k];
                    }
                    break;
                case 2:
                    for (k = 0; k < 3; k++) {
                        work.norm[k] = -carA->axis_y[k];
                    }
                    break;
                case 3:
                    for (k = 0; k < 3; k++) {
                        work.norm[k] = carA->axis_y[k];
                    }
                    break;
                }

                imp_mag = 0;
                for (k = 0; k < 3; k++) {
                    imp_mag += FMUL(work.norm[k], FMUL(carA->mass, carA->vel[k]) - FMUL(carB->mass, carB->vel[k]));
                }
                imp_mag = (int)(((long long)imp_mag << 12) / (carA->mass + carB->mass));
                for (k = 0; k < 3; k++) {
                    work.vec[k] = FMUL(work.norm[k], imp_mag);
                }

                if (imp_mag < 0) {
                    imp_mag = -imp_mag;
                }
                {
                    int dmg;
                    if (carA->state != 4 && carB->state != 4) {
                        dmg = imp_mag * 164;
                    } else {
                        dmg = imp_mag * 41;
                    }
                    imp_mag = dmg / 4096;
                }
                carA->impact += imp_mag;
                carB->impact += imp_mag;

                wA = 4096;
                wB = 4096;
                if (carA->state == 4) {
                    carB->hit_nz = work.norm[1];
                    carB->hit_nx = -work.norm[0];
                    carB->hit_edge = edge;
                    carB->hit_response = 0;
                    car_wall_hit_response(carB);
                    wB = 8192;
                    wA = 0;
                    carA->collision_flags |= 2;
                    carB->collision_flags |= 1;
                } else if (carB->state == 4) {
                    wA = wB + wA;
                    wB = 0;
                    carA->collision_flags |= 1;
                    carB->collision_flags |= 2;
                } else {
                    carA->collision_flags |= 2;
                    carB->collision_flags |= 2;
                }

                if (carA->state == 4 || carB->state == 4) {
                    for (k = 0; k < 3; k++) {
                        carA->vel[k] -= FMUL(wA, work.vec[k]);
                        carB->vel[k] += FMUL(wB, work.vec[k]);
                    }
                    for (k = 0; k < 3; k++) {
                        int n = (work.norm[k] * 5690) / 4096;
                        carA->vel[k] -= FMUL(wA, n);
                        carB->vel[k] += FMUL(wB, n);
                    }
                    for (k = 0; k < 3; k++) {
                        work.disp[k] = (g_gtmain_phys_dt_fixed * FMUL(pen, work.vec[k])) / 65536;
                    }
                    for (k = 0; k < 3; k++) {
                        carA->pos[k] -= FMUL(wA, work.disp[k]);
                        carB->pos[k] += FMUL(wB, work.disp[k]);
                    }
                    for (k = 0; k < 3; k++) {
                        int s = work.norm[k] >> 5;
                        carA->pos[k] -= (wA * s) / 4096;
                        carB->pos[k] += (wB * s) / 4096;
                    }
                } else {
                    int rA, rB;
                    int sn;

                    for (k = 0; k < 3; k++) {
                        carA->vel[k] -= FMUL(wA, work.vec[k]);
                        carB->vel[k] += FMUL(wB, work.vec[k]);
                    }
                    for (k = 0; k < 3; k++) {
                        int n = (work.norm[k] * 5690) / 4096;
                        carA->vel[k] -= FMUL(wA, n);
                        carB->vel[k] += FMUL(wB, n);
                    }
                    for (k = 0; k < 3; k++) {
                        work.disp[k] = (g_gtmain_phys_dt_fixed * FMUL(pen, work.vec[k])) / 65536;
                    }

                    SPAD->a[0] = -FMUL(wA, work.disp[0]);
                    SPAD->a[1] = -FMUL(wA, work.disp[1]);
                    SPAD->a[2] = -FMUL(wA, work.disp[2]);
                    SPAD->b[0] = FMUL(wB, work.disp[0]);
                    SPAD->b[1] = FMUL(wB, work.disp[1]);
                    SPAD->b[2] = FMUL(wB, work.disp[2]);
                    SPAD->a[3] = 0;
                    SPAD->b[3] = 0;

                    sn = (short)(work.norm[0] >> 3);
                    SPAD->a[0] -= FMUL(wA, sn);
                    SPAD->b[0] += FMUL(wB, sn);
                    sn = (short)(work.norm[1] >> 3);
                    SPAD->a[1] -= FMUL(wA, sn);
                    SPAD->b[1] += FMUL(wB, sn);
                    sn = (short)(work.norm[2] >> 3);
                    SPAD->a[2] -= FMUL(wA, sn);
                    SPAD->b[2] += FMUL(wB, sn);

                    rA = car_advance_check_wall(carA, SPAD->a, &outA, ADVANCE_PUSH);
                    rB = car_advance_check_wall(carB, SPAD->b, &outB, ADVANCE_PUSH);
                    if (rA != 0 && rB == 0) {
                        int p = wA * outA;
                        int sc = p / 4096;
                        for (k = 0; k < 3; k++) {
                            carB->pos[k] += FMUL(sc, work.disp[k]);
                        }
                    } else if (rA == 0 && rB != 0) {
                        int p = wB * outB;
                        int sc = p / 4096;
                        for (k = 0; k < 3; k++) {
                            carA->pos[k] -= FMUL(sc, work.disp[k]);
                        }
                    }
                }
            }
        }
    }
}

extern int g_gtmain_coll_buf_idx;
extern int g_gtmain_coll_local_corners[2][6][5][4][2];
extern unsigned char g_gtmain_coll_corner_valid[2][6][5][4];
extern short gt_sin_tbl[];
extern short gt_cos_tbl[];

typedef struct {
    char before_pos_padding[60];
    int pos[3];
    char before_state_padding[1689 - 72];
    signed char f699;
    char before_collision_flags_padding[1698 - 1690];
    unsigned char collision_flags;
    char pad2b[1790 - 1699];
    unsigned short heading;
    char before_corners_padding[1824 - 1792];
    int corners[2][4][2];
    char before_course_line_padding[1912 - 1888];
    unsigned char course_line;
    char before_corner_buf_padding[1961 - 1913];
    unsigned char corner_buf;
    unsigned char f7aa;
    unsigned char collision_disabled;
} CollisionReprojectState;

typedef struct {
    char before_sub_padding[40];
    CollisionReprojectState sub;
    char pad_end[3380 - (40 + sizeof(CollisionReprojectState))];
} CollisionReprojectCar;

void car_update_corners(int);

static inline void car_reproject_other_corners(CollisionReprojectCar *cars, int i, int count)
{
    CollisionReprojectState *sub_i = &cars[i].sub;
    int j, k, c, m;
    int pos_i[3];
    int delta[3];
    int buf = g_gtmain_coll_buf_idx;

    if (sub_i->collision_disabled != 0 || sub_i->course_line == 4) {
        return;
    }
    k = 0;
    {
        int ang = sub_i->heading & 0xfff;
        int sin_a = gt_sin_tbl[ang];
        int cos_a = gt_cos_tbl[ang];

        for (j = 0; j < count; j++) {
            if (i == j) {
                continue;
            }
            {
                CollisionReprojectCar *cj = &cars[j];
                CollisionReprojectState *sub_j = &cj->sub;
                if (cj->sub.collision_disabled == 0 && cj->sub.course_line != 4) {
                    for (m = 0; m < 3; m++) {
                        pos_i[m] = sub_i->pos[m];
                    }
                    {
                        int dz = sub_j->pos[2] - pos_i[2];
                        if (((-8192 - dz) ^ (8192 - dz)) > 0) {
                            for (c = 0; c < 4; c++) {
                                g_gtmain_coll_corner_valid[buf][i][k][c] = 0;
                            }
                        } else {
                            for (c = 0; c < 4; c++) {
                                int limit;
                                for (m = 0; m < 2; m++) {
                                    delta[m] = sub_j->corners[sub_j->corner_buf][c][m] - pos_i[m];
                                }
                                limit = 0x24000;
                                if (sub_i->f699 != 4 && sub_j->f699 != 4) {
                                    limit = 0x10000;
                                }
                                if (!gt_in_sym_limit(delta[0], limit) || !gt_in_sym_limit(delta[1], limit)) {
                                    g_gtmain_coll_corner_valid[buf][i][k][c] = 0;
                                    continue;
                                }
                                g_gtmain_coll_corner_valid[buf][i][k][c] = 1;
                                g_gtmain_coll_local_corners[buf][i][k][c][0] = FMUL(cos_a, delta[0]) + FMUL(sin_a, delta[1]);
                                g_gtmain_coll_local_corners[buf][i][k][c][1] = FMUL(-sin_a, delta[0]) + FMUL(cos_a, delta[1]);
                            }
                        }
                    }
                }
                k++;
            }
        }
    }
}

void car_collision_reproject_hits(CollisionReprojectCar *cars, int count)
{
    int i;

    for (i = 0; i < count; i++) {
        CollisionReprojectState *sub_i = &cars[i].sub;
        if ((sub_i->collision_flags & 2) != 0) {
            car_update_corners((int)sub_i);
            car_reproject_other_corners(cars, i, count);
        }
    }
}
