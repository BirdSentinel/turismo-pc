#include "angle_delta.h"
typedef struct {
    int lead_padding;
    int pre_gain_padding;
    short f08;
    short f0a;
    short f0c;
} AiParams;

typedef struct {
    int pad[5];
    int pos;
    int tail_padding[4];
} PitEntry;

typedef struct {
    int count;
    PitEntry entries[1];
} PitTable;

typedef struct {
    int pad[6];
    PitTable *pit;
} CourseLineTbl;

typedef struct {
    char before_steer_limits_padding[0x5c];
    short max_steer;
    short steer_rate;
} CarSub;

typedef struct {
    char lead_padding[0x0e];
    short steer;
    short f10;
    short throttle;
    short f14;
    short brake;
    short f18;
    char pad1a[0x06];
    unsigned char gear;
    unsigned char f21;
    char before_lap_padding[0x16];
    short lap;
    unsigned char f3a;
    char pad3b[0x159];
    CarSub sub;           /* 0x194 (404) */
    char between_sub_and_traction_padding[0x3c0];
    unsigned char traction_mode;   /* 0x5b4 (1460) */
    char after_traction_padding[0xe4];
    signed char f699;     /* 0x699 (1689) */
    signed char f69a;     /* 0x69a (1690) */
    char pad69b[5];
    unsigned char state;  /* 0x6a0 (1696) */
    char after_state_padding[2];
    unsigned char partial_throttle_active;   /* 0x6a3 (1699) */
    char before_params_padding[8];
    AiParams *params;     /* 0x6ac (1708) */
    int vx;               /* 0x6b0 (1712) */
    int vy;               /* 0x6b4 (1716) */
    int before_speed_padding;
    int speed;            /* 0x6bc (1724) */
    int lateral_speed;             /* 0x6c0 (1728) */
    char after_lateral_speed_padding[8];
    short f6cc;           /* 0x6cc (1740) */
    char pad6ce[0x26];
    unsigned char ai_recovery_state;   /* 0x6f4 (1780) */
    char before_heading_padding[9];
    short heading;        /* 0x6fe (1790) */
    int yaw_rate;         /* 0x700 (1792) */
    char before_track_pos_padding[8];
    int track_pos;        /* 0x70c (1804) */
    int f710;             /* 0x710 (1808) */
    signed char f714;     /* 0x714 (1812) */
    signed char f715;     /* 0x715 (1813) */
    signed char f716;     /* 0x716 (1814) */
    signed char f717;     /* 0x717 (1815) */
    signed char f718;     /* 0x718 (1816) */
    char after_ai_flags_padding[0x51];
    unsigned short f76a;  /* 0x76a (1898) */
    char pad76c[0x0c];
    unsigned char line_mode; /* 0x778 (1912) */
    unsigned char f779;
    unsigned char spd_mode;  /* 0x77a (1914) */
    char pad77b;
    int target_spd0;      /* 0x77c (1916) */
    int target_spd1;      /* 0x780 (1920) */
    char after_target_speed_padding[0x2b];
    unsigned char f7af;   /* 0x7af (1967) */
} Car;

extern int g_gtmain_race_clock_ticks;
extern int g_gtmain_tire_temp_max;
extern short gt_sin_tbl[];
extern short gt_cos_tbl[];
extern short g_gtmain_race_lap_limit;
extern int *g_gtmain_track_nodes_ptr;
extern CourseLineTbl *g_gtmain_course_line_tbl_ptr;

int ai_lerp_by_speed(AiParams *, int);
int course_line_toward_1(int);
int course_line_toward_2(int);
int course_line_rejoin(int);
void course_line_check_braking(Car *, int);
void car_set_line(int, int);
int car_set_drive_mode();
void car_apply_abs(Car *);
void car_apply_tcs(Car *);
int ai_clamp_control(int, int, int, int);
int ai_sample_lookahead(Car *, int, int *, int *);
int atan2_long(int, int);

#ifdef VERSION_EU
#define START_GRACE_TIME 2000
#else
#define START_GRACE_TIME 6000
#endif

static inline int dist_sq_fn(int *dxp, int *dyp)
{
    register int d __asm__("$2") = *dxp;
    register long long p1 __asm__("$6") = (long long)d * d;
    long long p2;
    if (p1 < 0) {
        p1 += 4095;
    }
    p1 >>= 12;
    p2 = (long long)*dyp * *dyp;
    if (p2 < 0) {
        p2 += 4095;
        p2 >>= 12;
        return (int)p1 + (int)p2;
    }
    p2 >>= 12;
    return (int)p1 + (int)p2;
}

static inline int approx_hypot(int vx, int vy)
{
    int avx = -vx;
    int avy = -vy;
    int mn;
    if (avx < 0) {
        avx = vx;
    }
    if (avy < 0) {
        avy = -avy;
    }
    mn = avx;
    if (avy < mn) {
        mn = avy;
    }
    return (avx + avy) - (mn >> 1);
}

int ai_drive_race(Car *car, int car_idx)
{
    int throttle_mode = 0;
    int brake_flag = 0;
    int oversteer_ratio = 0;
    int dx, dy;
    int steer_target;
    CarSub *sub = &car->sub;

    if (car->state == 6 || car->state == 7) {
        steer_target = 0;
    } else {
        if (car->line_mode != 4) {
            course_line_check_braking(car, car_idx);
        }
        if (car->f69a != 0 || (unsigned int)g_gtmain_race_clock_ticks < START_GRACE_TIME) {
            steer_target = 0;
            throttle_mode = 1;
        } else {
        int ang_idx = (unsigned short)car->heading & 0xfff;
        int sin_hdg = -gt_sin_tbl[ang_idx];
        int cos_hdg = gt_cos_tbl[ang_idx];
        int lookahead;
        int angle_diff;
        int abs_angle;
        int steer_dir;

        if (car->state == 3) {
            lookahead = 0x80000;
        } else if (car->state == 4 && car->f7af != 0) {
            lookahead = 0xa0000;
        } else {
            lookahead = ai_lerp_by_speed(car->params, car->speed);
        }
        ai_sample_lookahead(car, lookahead, &dx, &dy);
        angle_diff = angle_delta(atan2_long(-dx, dy), car->heading);
        abs_angle = angle_diff < 0 ? -angle_diff : angle_diff;

        switch (car->ai_recovery_state) {
        case 0:
            if (abs_angle >= 683) {
                car->ai_recovery_state = 1;
            }
            break;
        case 1:
            if (abs_angle < 341) {
                if (car->speed < 5691) {
                    car->ai_recovery_state = 2;
                } else {
                    car->ai_recovery_state = 0;
                }
            } else if (car->f21 & 0xc) {
                car->ai_recovery_state = 2;
            }
            break;
        case 2:
            if (abs_angle < 341 && car->speed >= 5691) {
                car->ai_recovery_state = 0;
            } else if (car->f21 & 0x3) {
                car->ai_recovery_state = 1;
            }
            break;
        }

        if (car->ai_recovery_state == 0 || car->ai_recovery_state == 2 || abs_angle < 341) {
            if (car->speed >= -2275) {
                steer_dir = 1;
                throttle_mode = 1;
                brake_flag = 0;
            } else {
                steer_dir = -1;
                throttle_mode = 0;
                brake_flag = 1;
            }
        } else {
            if (car->speed >= 2277) {
                steer_dir = 1;
                throttle_mode = 0;
                brake_flag = 1;
            } else {
                steer_dir = -1;
                throttle_mode = -1;
                brake_flag = 0;
            }
        }

        if (steer_dir == 0) {
            steer_target = 0;
        } else {
            if (throttle_mode == 1) {
                register int dist_sq __asm__("$21");
                int spd;
                int sy, sx;
                int cross;
                long long p3;
                int lat;
                long long p4;
                long long yaw_req;
                int err;

                dist_sq = dist_sq_fn(&dx, &dy);
                spd = approx_hypot(car->vx, car->vy);
                if (spd < 5690) {
                    sy = cos_hdg;
                    sx = sin_hdg;
                } else {
                    int vel_idx = atan2_long(-car->vx, car->vy) & 0xfff;
                    sx = -gt_sin_tbl[vel_idx];
                    sy = gt_cos_tbl[vel_idx];
                }
                {
                    int t1 = sy * dx;
                    int t2;
                    if (t1 < 0) {
                        t1 += 4095;
                    }
                    t1 >>= 12;
                    t2 = sx * dy;
                    if (t2 < 0) {
                        t2 += 4095;
                    }
                    t2 >>= 12;
                    cross = t1 - t2;
                }
                p3 = (long long)cross * spd;
                if (p3 < 0) {
                    p3 += 4095;
                }
                lat = (int)(p3 >> 12);
                p4 = (long long)(int)(((long long)lat << 12) / dist_sq) * 1304;
                if (p4 < 0) {
                    p4 += 4095;
                }
                yaw_req = p4 >> 12;
                err = -(int)yaw_req;
                if (car->speed < 0) {
                    err = (int)yaw_req;
                }
                if (err > 0) {
                    if (err < car->yaw_rate) {
                        steer_target = 0;
                    } else {
                        int prod = (err - car->yaw_rate) * car->params->f08;
                        if (prod < 0) {
                            prod += 4095;
                        }
                        steer_target = prod >> 12;
                        if (steer_target > sub->max_steer) {
                            oversteer_ratio = (steer_target << 12) / sub->max_steer;
                            steer_target = sub->max_steer;
                        }
                    }
                } else if (err < 0) {
                    if (car->yaw_rate < err) {
                        steer_target = 0;
                    } else {
                        int prod = (err - car->yaw_rate) * car->params->f08;
                        if (prod < 0) {
                            prod += 4095;
                        }
                        steer_target = prod >> 12;
                        if (steer_target < -sub->max_steer) {
                            oversteer_ratio = (-steer_target << 12) / sub->max_steer;
                            steer_target = -sub->max_steer;
                        }
                    }
                } else {
                    steer_target = 0;
                }
                steer_target += car->f6cc;
                if (steer_target > 512) {
                    steer_target = 512;
                } else if (steer_target < -512) {
                    steer_target = -512;
                }
            } else {
                if (angle_diff < -227) {
                    steer_target = -512;
                } else if (angle_diff >= 228) {
                    steer_target = 512;
                } else {
                    steer_target = (angle_diff * 9238) / 4096;
                }
            }
            if (steer_dir == -1) {
                steer_target = -steer_target;
            }
        }
        }
    }

    if (car->f699 == 2 || car->state != 0) {
        if (car->steer < steer_target) {
            car->steer += (sub->steer_rate * *(int *)0x1f800000) / 65536;
            if (car->steer > steer_target) {
                car->steer = steer_target;
            }
        } else if (car->steer > steer_target) {
            car->steer -= (sub->steer_rate * *(int *)0x1f800000) / 65536;
            if (car->steer < steer_target) {
                car->steer = steer_target;
            }
        }
    }

    if (car->state == 7) {
        car->f10 = 0;
        car->f14 = 0;
        car->throttle = 0;
        car->brake = 0;
        car->f18 = 0;
        return;
    }
    if (car->state == 5 || car->state == 6) {
        car->f10 = 0;
        car->throttle = 0;
        if (car->speed >= -1137 && car->speed < 1138 &&
            car->lateral_speed >= -1137 && car->lateral_speed < 1138) {
            car->f14 = 0;
            car->brake = 0;
            car->f18 = 0;
            car_set_drive_mode((int)car, 7);
        } else {
            car->f14 = 4096;
            car->brake = 4096;
            car->f18 = 4096;
            car_apply_abs(car);
        }
        return;
    }

    car->throttle = 0;
    car->brake = 0;
    car->f18 = 0;
    car->f10 = 0;
    car->f14 = 0;

    if (throttle_mode == 1) {
        int allow_lane_change;
        register int spd0 __asm__("$18");
        register int spd1 __asm__("$17");
        int spd_mode;

        if (car->speed < -1137 || car->speed >= 1138) {
            angle_delta(atan2_long(-car->vx, car->vy), car->heading);
        }
        allow_lane_change = 0;
        car->f7af = 0;
        if (car->line_mode == 4) {
            spd0 = 22760;
            spd1 = 22760;
            spd_mode = 3;
            car->f7af = 1;
        } else if (car->line_mode != 3) {
            spd0 = car->target_spd0;
            spd1 = car->target_spd1;
            spd_mode = car->spd_mode;
            allow_lane_change = 1;
        } else {
            int pos = car->track_pos;
            PitTable *pit = g_gtmain_course_line_tbl_ptr->pit;
            int track_len = *g_gtmain_track_nodes_ptr;
            PitEntry *entries = pit->entries;
            int pit_count = pit->count;

            if (pos < track_len / 2) {
                pos += track_len;
            }
            {
                int lap_limit = g_gtmain_race_lap_limit;
                if (lap_limit != 0) {
                    int max_laps = lap_limit;
                    unsigned int half = (unsigned int)(*g_gtmain_track_nodes_ptr) >> 1;
                    int lap = car->lap;
                    if ((unsigned int)car->track_pos < half) {
                        if (lap >= max_laps + 1) {
                            goto check_f3a;
                        }
                        goto pit_ok;
                    } else {
                        if (lap < max_laps) {
                            goto pit_ok;
                        }
                    }
check_f3a:
                    if ((car->f3a & 2) == 0) {
                        spd0 = car->target_spd0;
                        spd1 = car->target_spd1;
                        spd_mode = car->spd_mode;
                        goto pit_done;
                    }
                }
            }
pit_ok:
            if (g_gtmain_tire_temp_max != 0) {
                if (pos < *(int *)((char *)entries + 60)) {
                    spd0 = 0x21e54;
                    if (car->target_spd0 < spd0) {
                        spd0 = car->target_spd0;
                    }
                    spd1 = 0x21e54;
                    if (car->target_spd1 < spd1) {
                        spd1 = car->target_spd1;
                    }
                    spd_mode = 4;
                } else if (pos < *(int *)((char *)entries + 100) ||
                           pos < *(int *)((char *)entries + pit_count * 40 - 100)) {
                    spd0 = 0x1c56c;
                    spd1 = 0x1c56c;
                    spd_mode = 3;
                    car->f7af = 1;
                } else {
                    spd0 = car->target_spd0;
                    spd1 = car->target_spd1;
                    spd_mode = car->spd_mode;
                }
            } else {
                spd0 = car->target_spd0;
                spd1 = car->target_spd1;
                spd_mode = car->spd_mode;
            }
pit_done:
            allow_lane_change = 0;
        }

        switch (spd_mode) {
        case 3:
            car->throttle = ai_clamp_control(car->speed, spd1 - 2276, 3072, -8192);
            if (car->throttle == 4096 || car->throttle == 0) {
                car->partial_throttle_active = 0;
            } else {
                car->partial_throttle_active = 1;
            }
            if (car->speed > spd1 && car->throttle == 0) {
                int p = ai_clamp_control(car->speed, spd1 - 2276, 0, 4096) * car->f76a;
                if (p < 0) {
                    p += 4095;
                }
                car->brake = car->f18 = (unsigned int)p >> 12;
            }
            break;
        case 4:
            car->throttle = ai_clamp_control(car->speed, spd1 - 2276, 3072, -4096);
            if (car->throttle == 4096 || car->throttle == 0) {
                car->partial_throttle_active = 0;
            } else {
                car->partial_throttle_active = 1;
            }
            if (car->speed > spd1 && car->throttle == 0) {
                int p = ai_clamp_control(car->speed, spd1 - 2276, -2048, 4096) * car->f76a;
                if (p < 0) {
                    p += 4095;
                }
                car->brake = car->f18 = (unsigned int)p >> 12;
            }
            break;
        case 1:
            car->throttle = ai_clamp_control(car->speed, spd0 - 2276, 3072, -2048);
            if (car->throttle == 4096 || car->throttle == 0) {
                car->partial_throttle_active = 0;
            } else {
                car->partial_throttle_active = 1;
            }
            {
                register int over_spd __asm__("$2") = car->speed > spd0;
                if (over_spd && car->throttle == 0) {
                    int p = ai_clamp_control(car->speed, spd1 - 2276, -8192, 4096) * car->f76a;
                    if (p < 0) {
                        p += 4095;
                    }
                    car->brake = car->f18 = (unsigned int)p >> 12;
                }
            }
            break;
        case 0:
            car->throttle = 4096;
            break;
        }

        if (car->line_mode != 3) {
            if (car->f710 != 0 && allow_lane_change) {
                int cur = car->line_mode;
                int next_line;
                if (car->f715 == 0) {
                    next_line = course_line_toward_2(cur);
                    if (next_line != -1) {
                        car_set_line((int)car, next_line);
                        goto done_lane;
                    }
                }
                if (car->f716 == 0) {
                    next_line = course_line_toward_1(cur);
                    if (next_line != -1) {
                        car_set_line((int)car, next_line);
                        goto done_lane;
                    }
                }
            }
            if (allow_lane_change) {
                if (car->f714 + car->f715 + car->f716 + car->f717 + car->f718 == 0) {
                    int next_line = course_line_rejoin(car->line_mode);
                    if (next_line != -1) {
                        car_set_line((int)car, next_line);
                    }
                } else {
                    int b7 = car->f717;
                    int b8 = car->f718;
                    int both = (b7 != 0 && b8 != 0);
                    int either = (b7 != 0 || b8 != 0);
                    if (either && !both) {
                        int lmode = car->line_mode;
                        int next_line;
                        if (b7 != 0) {
                            next_line = course_line_toward_1(lmode);
                            if (next_line != -1) {
                                car_set_line((int)car, next_line);
                                goto done_lane;
                            }
                        }
                        if (b8 != 0) {
                            next_line = course_line_toward_2(lmode);
                            if (next_line != -1) {
                                car_set_line((int)car, next_line);
                            }
                        }
                    }
                }
            }
        } else {
            if (car->f717 != 0 && car->f715 != 0) {
                car->throttle = car->throttle / 2;
            }
        }
done_lane:
        car->f10 = car->throttle;
        car->f14 = car->brake;
        car_apply_tcs(car);
        car_apply_abs(car);
        if (car->f699 == 2 || car->state != 0) {
            *(unsigned char *)(0x1f8001fc + (car_idx << 2)) = 0;
        }
    } else {
        if (throttle_mode == -1) {
            *(unsigned char *)(0x1f8001fc + (car_idx << 2)) = 1;
            car->throttle = 4096;
        } else {
            *(unsigned char *)(0x1f8001fc + (car_idx << 2)) = 0;
            car->throttle = 0;
        }
        if (brake_flag == 0) {
            car->f18 = 0;
            car->brake = 0;
        } else {
            car->f18 = 4096;
            car->brake = 4096;
        }
        car->f10 = car->throttle;
        car->f14 = car->brake;
        car_apply_abs(car);
    }

    if (oversteer_ratio != 0 && car->gear >= 2) {
        int excess = oversteer_ratio - 4096;
        int prod = car->params->f0a * excess;
        int scale;
        int brk_prod;
        if (prod < 0) {
            prod += 4095;
        }
        scale = 4096 - (prod >> 12);
        if (scale < 0) {
            scale = 0;
        }
        car->throttle = (scale * car->throttle) / 4096;
        car->f10 = car->throttle;
        brk_prod = car->params->f0c * excess;
        if (brk_prod < 0) {
            brk_prod += 4095;
        }
        excess = brk_prod >> 12;
        car->brake += excess;
        if (car->brake > 4096) {
            car->brake = 4096;
        }
        car->f18 = car->f14 = car->brake;
        car_apply_abs(car);
    }

    if (car->traction_mode != 0) {
        return;
    }
    if ((car->steer >= 23 && car->yaw_rate < -227) ||
        (car->steer < -22 && car->yaw_rate >= 228)) {
        int abs_steer = car->steer;
        if (abs_steer < 0) {
            abs_steer = -abs_steer;
        }
        if (abs_steer >= 228) {
            abs_steer = 4096;
        } else {
            abs_steer = (abs_steer << 12) / 227;
        }
        abs_steer = 4096 - abs_steer / 2;
        car->throttle = (abs_steer * car->throttle) / 4096;
        car->f10 = car->throttle;
    }
}
