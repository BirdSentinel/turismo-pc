#include "car_physics.h"
struct PitLaneNode {
    int f0;
    int f4;
    int f8;
    int fc;
    int f10;
    int f14;
    int f18;
    int f1c;
    int f20;
    int f24;
};

struct PitLaneTable {
    int count;
    struct PitLaneNode entries[1];
};

typedef struct {
    int before_pit_padding[6];
    struct PitLaneTable *pit;
} CourseLineTbl;

struct PitStateWheel {
    unsigned char before_wear_padding[0x18];
    int wear;
    unsigned char pad1c[0x28];
};

struct PitStateCar {
    unsigned char lead_padding[0x0c];
    unsigned short f0c;
    unsigned char pad0e[0x2a];
    short f38;
    unsigned char f3a;
    unsigned char pad3b[0x55];
    struct PitStateWheel wheels[4];
    unsigned char after_wheels_padding[0x4f9];
    signed char f699;
    unsigned char pad69a[5];
    signed char f69f;
    unsigned char drive_mode;
    unsigned char after_drive_mode_padding;
    unsigned char collision_flags;
    unsigned char before_speed_padding[0x19];
    int f6bc;
    int side_speed;
    unsigned char after_side_speed_padding[0x48];
    unsigned int f70c;
    unsigned char after_course_dist_padding[0x98];
    unsigned char race_finished;
    unsigned char before_pedal_flags_padding[5];
    unsigned char f7ae;
};

extern int g_gtmain_tire_temp_max;
#if defined(VERSION_US) || defined(VERSION_EU)
extern int g_gtmain_tire_temp_cold_min;
#endif
extern signed char g_gtmain_pit_menu_stage_flag;
extern short g_gtmain_race_lap_limit;
extern int *g_gtmain_track_nodes_ptr;
extern int g_gtmain_frame_rate_alias;
extern CourseLineTbl *g_gtmain_course_line_tbl_ptr;

void car_reset(int);
int car_set_drive_mode(int, int);
void car_mark_finished();
void car_set_notice(int, int, int);

void car_update_pit_state(struct PitStateCar *a0, int a1, int a2)
{
    struct PitLaneTable *pit = g_gtmain_course_line_tbl_ptr->pit;
    int track_len;
    int count;
    struct PitLaneNode *entries;
    int lap_done;

    if (pit == 0) {
        return;
    }

    track_len = *g_gtmain_track_nodes_ptr;
    count = pit->count;
    entries = pit->entries;

    if (a1 < track_len / 2) {
        a1 += track_len;
    }
    if (a2 < track_len / 2) {
        a2 += track_len;
    }

    if (a0->f0c != 0) {
        car_set_notice((int)a0, 11, 0);
    }

    if (a0->f3a & 1) {
        if (a0->f699 == 2 || a0->drive_mode != 0 || (a0->f3a & 0x10) == 0) {
            return;
        }
        if (entries[3].f14 < a1 && a1 < entries[count - 2].f14) {
            if (entries[count - 3].f14 < a2 && entries[count - 3].f14 >= a1) {
                car_set_drive_mode((int)a0, 4);
                car_set_notice((int)a0, 12, g_gtmain_frame_rate_alias * 2);
                return;
            }
            if ((a0->f6bc < -5690 || a0->f6bc > 5690 || a0->side_speed < -5690 || a0->side_speed > 5690) && a0->collision_flags == 0) {
                car_set_notice((int)a0, 2, 0);
            }
        }
        return;
    }

    if (a0->f699 != 0 && (a0->f3a & 8) == 0) {
        return;
    }

    lap_done = 0;
    if (g_gtmain_race_lap_limit != 0) {
        int lim = g_gtmain_race_lap_limit;
        int lap = a0->f38;
        if ((a0->f70c < ((unsigned int)*g_gtmain_track_nodes_ptr >> 1) ? lap >= lim + 1 : lap >= lim) && (a0->f3a & 2) == 0) {
            lap_done = 1;
        }
    }

    switch (a0->drive_mode) {
    case 2:
        if (lap_done != 0) {
            car_set_drive_mode((int)a0, 4);
            car_set_notice((int)a0, 8, g_gtmain_frame_rate_alias * 2);
            return;
        }
        if (g_gtmain_tire_temp_max == 0) {
            car_set_drive_mode((int)a0, 4);
            car_set_notice((int)a0, 9, g_gtmain_frame_rate_alias * 2);
            return;
        }
        {
            int target = entries[a0->f69f].f14 - 0x140000;
            if (a2 < target && a1 >= target) {
                if (a0->f6bc <= 0x1e8fb) {
                    car_set_drive_mode((int)a0, 3);
                } else {
                    car_set_drive_mode((int)a0, 4);
                    if (lap_done == 0) {
                        car_set_notice((int)a0, 7, g_gtmain_frame_rate_alias * 2);
                    }
                }
                return;
            }
        }
        if (lap_done == 0 && g_gtmain_tire_temp_max != 0) {
            car_set_notice((int)a0, 10, 0);
        }
        if (a0->f699 == 0 && (a0->f3a & 0x10) == 0) {
            car_set_drive_mode((int)a0, 0);
            car_set_notice((int)a0, 0, 0);
        }
        break;

    case 3:
        if (a0->f0c == 0) {
#if defined(VERSION_US) || defined(VERSION_EU)
            int worn = 0;
            int i;
            int target;
            for (i = 0; i < 4; i++) {
                if (a0->wheels[i].wear != g_gtmain_tire_temp_cold_min) {
                    worn++;
                }
            }
            target = entries[a0->f69f].f14;
            if (worn != 0 && a2 < target && a1 >= target) {
                car_reset((int)a0);
                if (g_gtmain_pit_menu_stage_flag != 0) {
                    a0->f0c = 1;
                } else {
                    a0->f0c = g_gtmain_frame_rate_alias * 5;
                    car_set_notice((int)a0, 11, 0);
                }
            } else if (a1 >= target + 0x10000) {
                car_set_drive_mode((int)a0, 4);
                a0->f3a &= 0xfb;
            }
#else
            int target = entries[a0->f69f].f14;
            if (a2 < target && a1 >= target) {
                car_reset((int)a0);
                if (g_gtmain_pit_menu_stage_flag != 0) {
                    a0->f0c = 1;
                } else {
                    a0->f0c = g_gtmain_frame_rate_alias * 5;
                    car_set_notice((int)a0, 11, 0);
                }
            } else if (a1 >= target + 0x10000) {
                car_set_drive_mode((int)a0, 4);
                a0->f3a &= 0xfb;
            }
#endif
        } else if (a0->f0c == g_gtmain_frame_rate_alias) {
            car_reset_tires((CarPhys *)a0);
        }
        break;

    case 4:
        if (a0->f699 == 0 && (a0->f3a & 0x10) == 0 && a1 < track_len) {
            car_set_drive_mode((int)a0, 0);
            car_set_notice((int)a0, 0, 0);
        }
        {
            int t1, t2;
            if (a0->f699 != 0 || a0->race_finished != 0) {
                t1 = entries[count - 1].f14;
                t2 = entries[count - 2].f14;
            } else {
                t1 = entries[count - 2].f14;
                t2 = entries[count - 3].f14;
            }
            if (a2 < t1 && a1 >= t1) {
                if (a0->race_finished == 0) {
                    car_set_drive_mode((int)a0, 0);
                    if (lap_done == 0) {
                        car_set_notice((int)a0, 6, g_gtmain_frame_rate_alias * 2);
                    }
                } else {
                    car_mark_finished(a0);
                }
                a0->f3a &= 0xf7;
            } else if (a1 >= t2) {
                if (lap_done == 0) {
                    if ((a0->f7ae & 0xf) == 15) {
                        car_set_notice((int)a0, 5, 0);
                    } else {
                        car_set_notice((int)a0, 4, 0);
                    }
                }
            } else if (lap_done == 0 && g_gtmain_tire_temp_max != 0) {
                car_set_notice((int)a0, 10, 0);
            }
        }
        break;

    default:
        if ((a0->f699 == 0 && (a0->f3a & 0x10) == 0) || (a0->f699 != 0 && lap_done != 0)) {
            return;
        }
        {
            int t;
            if (a0->f699 != 0) {
                t = entries[0].f14;
            } else {
                t = entries[1].f14;
            }
            if (a2 < t && a1 >= t) {
                car_set_drive_mode((int)a0, 2);
                return;
            }
        }
        if ((a0->f3a & 0x10) != 0 && a0->f699 != 0 && a2 < entries[1].f14 && a1 >= entries[1].f14) {
            car_set_drive_mode((int)a0, 2);
        }
        break;
    }
}
