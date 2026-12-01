typedef struct {
    char before_bounds_padding[404];
    int y_max;
    int y_min_neg;
    short width;
} CarSweepBounds;

typedef struct {
    char lead_padding[40];
    char sub[1912];
    unsigned char course_line;
    char before_collision_disabled_padding[2003 - 1953];
    unsigned char collision_disabled;
    char tail_padding[3380 - 2004];
} RaceCarSlotRecord;

extern int g_gtmain_coll_buf_idx;
extern int g_gtmain_coll_local_corners[2][6][5][4][2];
extern unsigned char g_gtmain_coll_corner_valid[2][6][5][4];
extern short g_gtmain_coll_toi_frac[6][5];
extern unsigned char g_gtmain_coll_contact_edge[6][5];
extern unsigned char g_gtmain_coll_contact_face[6][5];

#define OUTCODE_61F1C(x, y, ymax, ymin, xmin, xmax) ({ \
    int _c = 0; \
    if ((y) >= (ymax)) _c |= 8; \
    if ((y) <= (ymin)) _c |= 4; \
    if ((x) <= (xmin)) _c |= 2; \
    if ((x) >= (xmax)) _c |= 1; \
    _c; \
})

static int car_collision_sweep_pair(int i, int k, CarSweepBounds *sub, int *out_c, int *out_edge)
{
    int best_t = 4096;
    int buf = g_gtmain_coll_buf_idx;
    int best_c = -1;
    int best_edge = -1;
    int y_max = sub->y_max;
    int y_min_neg = sub->y_min_neg;
    int x_max = sub->width / 2;
    int c;

    for (c = 0; c < 4; c++) {
        int x0, y0, x1, y1;
        int code0, code1, diff;

        if ((signed char)g_gtmain_coll_corner_valid[1 - buf][i][k][c] == 0) {
            continue;
        }
        if ((signed char)g_gtmain_coll_corner_valid[buf][i][k][c] == 0) {
            continue;
        }

        x0 = g_gtmain_coll_local_corners[1 - buf][i][k][c][0];
        y0 = g_gtmain_coll_local_corners[1 - buf][i][k][c][1];
        code0 = OUTCODE_61F1C(x0, y0, y_max, -y_min_neg, -x_max, x_max);
        if (code0 == 0) {
            continue;
        }

        x1 = g_gtmain_coll_local_corners[buf][i][k][c][0];
        y1 = g_gtmain_coll_local_corners[buf][i][k][c][1];
        code1 = OUTCODE_61F1C(x1, y1, y_max, -y_min_neg, -x_max, x_max);
        if ((code0 & code1) != 0) {
            continue;
        }

        diff = code0 ^ code1;
        if (diff & 8) {
            int t = ((long long)(y_max - y0) << 12) / (long long)(y1 - y0);
            if (t < best_t) {
                int ix = x0 + ({ int _t = t * (x1 - x0); if (_t < 0) _t += 4095; _t >> 12; });
                if (((-x_max - ix) ^ (x_max - ix)) < 0) {
                    best_t = t;
                    best_c = c;
                    best_edge = 0;
                }
            }
        }
        if (diff & 4) {
            int t = ((long long)(-y_min_neg - y0) << 12) / (long long)(y1 - y0);
            if (t < best_t) {
                int ix = x0 + ({ int _t = t * (x1 - x0); if (_t < 0) _t += 4095; _t >> 12; });
                if (((-x_max - ix) ^ (x_max - ix)) < 0) {
                    best_t = t;
                    best_c = c;
                    best_edge = 1;
                }
            }
        }
        if (diff & 2) {
            int t = ((long long)(-x_max - x0) << 12) / (long long)(x1 - x0);
            if (t < best_t) {
                int iy = y0 + ({ int _t = t * (y1 - y0); if (_t < 0) _t += 4095; _t >> 12; });
                if (((-y_min_neg - iy) ^ (y_max - iy)) < 0) {
                    best_t = t;
                    best_c = c;
                    best_edge = 2;
                }
            }
        }
        if (diff & 1) {
            int t = ((long long)(x_max - x0) << 12) / (long long)(x1 - x0);
            if (t < best_t) {
                int iy = y0 + ({ int _t = t * (y1 - y0); if (_t < 0) _t += 4095; _t >> 12; });
                if (((-y_min_neg - iy) ^ (y_max - iy)) < 0) {
                    best_t = t;
                    best_c = c;
                    best_edge = 3;
                }
            }
        }
    }

    *out_c = best_c;
    *out_edge = best_edge;
    return best_t;
}

void car_collision_detect_pairs(RaceCarSlotRecord *cars, int count)
{
    int i, j, k;
    int a, b;

    for (i = 0; i < count; i++) {
        void *sub = &cars[i].sub;
        if (cars[i].collision_disabled == 0 && cars[i].course_line != 4) {
            k = 0;
            for (j = 0; j < count; j++) {
                if (i != j) {
                    RaceCarSlotRecord *cj = cars + j;
                    if (cj->collision_disabled == 0 && cj->course_line != 4) {
                        g_gtmain_coll_toi_frac[i][k] = car_collision_sweep_pair(i, k, (CarSweepBounds *)sub, &a, &b);
                        g_gtmain_coll_contact_edge[i][k] = a;
                        g_gtmain_coll_contact_face[i][k] = b;
                    }
                    k++;
                }
            }
        }
    }
}
