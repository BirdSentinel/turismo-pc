struct CollisionCarBounds {
    int front;
    int rear;
    short width;
};

struct CollisionCarPhys {
    unsigned char before_pos_padding[60];
    int pos_x;
    int pos_z;
    unsigned char after_pos_padding[1621];
    signed char car_state;
    unsigned char pad69a[100];
    unsigned short yaw;
    unsigned char after_yaw_padding[120];
    unsigned char mode;
    unsigned char after_mode_padding[50];
    unsigned char inactive;
    unsigned char pad7ac[12];
    int push[2];
};

struct CollisionCarEntry {
    unsigned char before_phys_padding[40];
    struct CollisionCarPhys phys;
    unsigned char pad_after_phys[3380 - 40 - sizeof(struct CollisionCarPhys)];
};

extern int g_gtmain_coll_buf_idx;
extern unsigned char g_gtmain_coll_corner_valid[2][6][5][4];
extern int g_gtmain_coll_local_corners[2][6][5][4][2];
extern short gt_sin_tbl[];
extern short gt_cos_tbl[];

void car_collision_separate(struct CollisionCarEntry *cars, int count)
{
    int i, j, k;
    int cx[4];
    int cz[4];
    int hit[4];
    int norm[2];

    for (i = 0; i < count; i++) {
        struct CollisionCarPhys *pi = &cars[i].phys;
        struct CollisionCarBounds *b = (struct CollisionCarBounds *)((char *)&cars[i] + 444);
        int front = (b->front * 15) / 16;
        int rear = (b->rear * 15) / 16;
        int half_w = (b->width * 15) / 32;
        int m;

        for (m = 0; m < 2; m++) {
            pi->push[m] = 0;
        }

        if (pi->inactive == 0 && pi->mode != 4) {
            k = 0;
            for (j = 0; j < count; j++) {
                if (i != j) {
                    struct CollisionCarPhys *pj = &cars[j].phys;
                    if (pj->inactive == 0 && pj->mode != 4) {
                        int any_hit = 0;
                        int c;
                        for (c = 0; c < 4; c++) {
                            hit[c] = 0;
                            if ((signed char)g_gtmain_coll_corner_valid[g_gtmain_coll_buf_idx][i][k][c] != 0) {
                                int lx = g_gtmain_coll_local_corners[g_gtmain_coll_buf_idx][i][k][c][0];
                                if (lx < half_w && lx > -half_w) {
                                    int lz = g_gtmain_coll_local_corners[g_gtmain_coll_buf_idx][i][k][c][1];
                                    if (lz < front && lz > -rear) {
                                        any_hit = 1;
                                        cx[c] = lx;
                                        cz[c] = lz;
                                        hit[c] = 1;
                                    }
                                }
                            }
                        }

                        if (any_hit) {
                            short cos_y = gt_cos_tbl[pi->yaw & 0xfff];
                            short sin_y = gt_sin_tbl[pi->yaw & 0xfff];
                            int rx = ({ long long _t = (long long)cos_y * (long long)(pj->pos_x - pi->pos_x); if (_t < 0) _t += 4095; (int)(_t >> 12); })
                                   + ({ long long _t = (long long)sin_y * (long long)(pj->pos_z - pi->pos_z); if (_t < 0) _t += 4095; (int)(_t >> 12); });
                            int rz = -({ long long _t = (long long)sin_y * (long long)(pj->pos_x - pi->pos_x); if (_t < 0) _t += 4095; (int)(_t >> 12); })
                                   + ({ long long _t = (long long)cos_y * (long long)(pj->pos_z - pi->pos_z); if (_t < 0) _t += 4095; (int)(_t >> 12); });
                            int max_pen;
                            int side;
                            int abs_rx = (rx < 0) ? -rx : rx;
                            int abs_rz = (rz < 0) ? -rz : rz;

                            max_pen = 0;
                            side = -1;
                            if (abs_rz < abs_rx) {
                                int n;
                                for (n = 0; n < 4; n++) {
                                    if (hit[n]) {
                                        int d = (rx > 0) ? (half_w - cx[n]) : (half_w + cx[n]);
                                        int pen = (d << 12) / (half_w * 2);
                                        if (pen > max_pen) {
                                            max_pen = pen;
                                            side = (rx > 0) ? 3 : 2;
                                        }
                                    }
                                }
                            } else {
                                int n;
                                for (n = 0; n < 4; n++) {
                                    if (hit[n]) {
                                        int pen;
                                        if (rz > 0) pen = ((front - cz[n]) << 12) / (front + rear);
                                        else pen = ((rear + cz[n]) << 12) / (front + rear);
                                        if (pen > max_pen) {
                                            max_pen = pen;
                                            side = (rz > 0) ? 0 : 1;
                                        }
                                    }
                                }
                            }

                            if (max_pen != 0) {
                                int force;
                                int a;
                                switch (side) {
                                case 0:
                                    norm[0] = -sin_y;
                                    norm[1] = cos_y;
                                    break;
                                case 1:
                                    norm[0] = sin_y;
                                    norm[1] = -cos_y;
                                    break;
                                case 3:
                                    norm[0] = cos_y;
                                    norm[1] = sin_y;
                                    break;
                                case 2:
                                    norm[0] = -cos_y;
                                    norm[1] = -sin_y;
                                    break;
                                }

                                max_pen += 2048;
                                if (max_pen > 4096) {
                                    max_pen = 4096;
                                }
                                force = ({ long long _t = (long long)max_pen * 313601; if (_t < 0) _t += 4095; (int)(_t >> 12); });

                                for (a = 0; a < 2; a++) {
                                    int imp = ({ long long _t = (long long)force * norm[a]; if (_t < 0) _t += 4095; (int)(_t >> 12); });
                                    if (pj->car_state == 4) {
                                        pi->push[a] -= imp * 2;
                                    } else if (pi->car_state == 4) {
                                        pj->push[a] += imp * 2;
                                    } else {
                                        pj->push[a] += imp;
                                        pi->push[a] -= imp;
                                    }
                                }
                            }
                        }
                    }
                    k++;
                }
            }
        }
    }
}
