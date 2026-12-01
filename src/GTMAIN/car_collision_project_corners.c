#include "gt_phys_math.h"

typedef struct {
    char before_pos_padding[60];
    int pos[3];
    char after_pos_padding[1689 - 72];
    signed char f699;
    char before_heading_padding[1790 - 1690];
    unsigned short heading;
    char before_corners_padding[1824 - 1792];
    int corners[2][4][2];
    char before_line_padding[1912 - 1888];
    unsigned char line_mode;
    char before_corner_buf_padding[1961 - 1913];
    unsigned char corner_buf;
    unsigned char f7aa;
    unsigned char is_ghost;
} CarCollisionPhysState;

typedef struct {
    char slot_header_padding[40];
    CarCollisionPhysState sub;
    char pad_end[3380 - (40 + sizeof(CarCollisionPhysState))];
} CarCollisionSlot;

extern int g_gtmain_coll_buf_idx;
extern int g_gtmain_coll_local_corners[2][6][5][4][2];
extern unsigned char g_gtmain_coll_corner_valid[2][6][5][4];
extern short gt_sin_tbl[];
extern short gt_cos_tbl[];

static inline void project_opponent_corners_for_car(CarCollisionSlot *cars, int i, int count)
{
    CarCollisionPhysState *sub_i = &cars[i].sub;
    int j, k, c, m;
    int pos_i[3];
    int delta[3];
    int buf = g_gtmain_coll_buf_idx;

    if (sub_i->is_ghost != 0 || sub_i->line_mode == 4) {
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
                CarCollisionSlot *cj = &cars[j];
                CarCollisionPhysState *sub_j = &cj->sub;
                if (cj->sub.is_ghost == 0 && cj->sub.line_mode != 4) {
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
                                g_gtmain_coll_local_corners[buf][i][k][c][0] = ({ long long _p = (long long)(cos_a) * (delta[0]); if (_p < 0) _p += 4095; (int)(_p >> 12); }) + ({ long long _p = (long long)(sin_a) * (delta[1]); if (_p < 0) _p += 4095; (int)(_p >> 12); });
                                g_gtmain_coll_local_corners[buf][i][k][c][1] = ({ long long _p = (long long)(-sin_a) * (delta[0]); if (_p < 0) _p += 4095; (int)(_p >> 12); }) + ({ long long _p = (long long)(cos_a) * (delta[1]); if (_p < 0) _p += 4095; (int)(_p >> 12); });
                            }
                        }
                    }
                }
                k++;
            }
        }
    }
}

void car_collision_project_corners(CarCollisionSlot *cars, int count)
{
    int i;
    g_gtmain_coll_buf_idx = 1 - g_gtmain_coll_buf_idx;
    for (i = 0; i < count; i++) {
        project_opponent_corners_for_car(cars, i, count);
    }
}
