typedef struct {
    int x, y, z;
} RaceInitPos;

typedef struct {
    short f00;
    short f02;
    short f04;
    short f06;
    short f08;
    short f0a;
    short pad0c[6];
} RaceInitWheelPose;

typedef struct {
    short lead_reserved;
    short before_axial_reserved;
    short f04;
    short tail_reserved;
} RaceInitModelWheel;

typedef struct {
    unsigned char before_wheels_padding[16];
    RaceInitModelWheel wheels[4];
} RaceInitCarModel;

typedef struct {
    unsigned char lead_padding[12];
    int f00c;
    short f010;
    short after_entry_padding;
    int f014;
    short f018;
    short f01a;
    void *f01c;
    int f020;
    int before_phys_padding;
    unsigned char f028[428];
    short front_half_track;
    short rear_half_track;
    unsigned char after_track_padding[1128];
    short f640;
    short f642;
    short between_wheel_radii_padding[2];
    short f648;
    short f64a;
    unsigned char pad64c[396];
    int travel_distance;
    unsigned char pad7dc[24];
    RaceInitWheelPose wheels[4];
    unsigned char after_wheels_padding[88];
    signed char f8ac;
    signed char f8ad;
    unsigned char pad8ae[6];
    RaceInitPos pos;
    short before_yaw_padding;
    unsigned short yaw;
    unsigned char after_yaw_padding[64];
    RaceInitPos pos_save;
    int f910;
    int f914;
    int f918;
    int f91c;
    RaceInitCarModel *f920;
    unsigned short f924;
    unsigned short f926;
    short f928;
    short f92a;
    unsigned char pad92c[1032];
} RaceInitCarSlot;

extern int g_gtmain_replay_flag_alias;
extern int g_gtmain_fps_mode_alias;
extern int g_gtmain_frame_rate_alias;
extern int g_gtmain_phys_dt_fixed;
extern signed char g_gtmain_start_countdown_enable;
extern short start_countdown_seconds;
extern short start_countdown_frames;
extern char g_gtmain_session_settings[];
extern int g_gtmain_active_event_kind;
extern short g_gtmain_finish_phase_timer;
extern short g_gtmain_finish_phase;
extern short g_gtmain_active_car_count;
extern int g_gtmain_entry1_model_ptr;
extern unsigned char g_gtmain_replay_primary_input_stream[];
extern unsigned char g_gtmain_replay_ghost_input_stream[];
extern char g_gtmain_car_slots[];
extern char g_gtmain_race_entries[];
extern char g_gtmain_car_specs[];
extern char g_gtmain_player_car_records[];
static unsigned short k_gtmain_car_init_ctrl_flags[4] = { 0, 3, 1, 0 };
extern short gt_sin_tbl[];
extern short gt_cos_tbl[];
extern short g_gtmain_total_entrant_slots;

void clear_distance_checkpoint_times(void);
void clear_ots(int);
void load_race_params(void);
void apply_game_mode_settings();
int grid_course_sector(void);
void *crt_memset(void *, int, unsigned int);
void car_model_half_extents();
void place_car_on_grid();
void reset_car_buffer();
void car_init();
void update_car_render_pose();
void init_tachometer();
void init_race_cars(void);
void load_championship_points();
void sort_race_standings(void);

#ifdef VERSION_EU
#define FPS_60_1FE68 50
#define FPS_30_1FE68 25
#define DT_60_1FE68 1310
#define DT_30_1FE68 2621
#else
#define FPS_60_1FE68 60
#define FPS_30_1FE68 30
#define DT_60_1FE68 1092
#define DT_30_1FE68 2184
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
#define START_SEC_1FE68 9
#else
#define START_SEC_1FE68 8
#endif

void init_race_state(void)
{
    int mode;
    short *sin_t = gt_sin_tbl;
    short *cos_t = gt_cos_tbl;
    int grid_sector;
    int i;
    RaceInitCarSlot *car;

    mode = g_gtmain_replay_flag_alias;
    clear_distance_checkpoint_times();
    clear_ots(2);

    switch (g_gtmain_fps_mode_alias) {
    case 1:
        g_gtmain_frame_rate_alias = FPS_60_1FE68;
        g_gtmain_phys_dt_fixed = DT_60_1FE68;
        break;
    case 0:
    case 2:
        g_gtmain_frame_rate_alias = FPS_30_1FE68;
        g_gtmain_phys_dt_fixed = DT_30_1FE68;
        break;
    }

    {
        short s = (g_gtmain_start_countdown_enable != 0) ? START_SEC_1FE68 : 0;
        start_countdown_seconds = s;
        start_countdown_frames = s * g_gtmain_frame_rate_alias;
    }

    load_race_params();
    apply_game_mode_settings();

    {
        int inactive_timer = -1;
        int b1;
        unsigned char *bfd;
        __asm__ ("" : "=r"(inactive_timer) : "0"(inactive_timer));
        b1 = *(unsigned char *)&g_gtmain_active_event_kind;
        __asm__ ("" : "=r"(b1) : "0"(b1), "r"(inactive_timer));
        bfd = (unsigned char *)g_gtmain_session_settings;
        __asm__ ("" : "=r"(bfd) : "0"(bfd), "r"(b1));
        g_gtmain_finish_phase_timer = inactive_timer;
        g_gtmain_finish_phase = 0;
        if (b1 == 4 && bfd[4] == 1 && bfd[5] == 6) {
            g_gtmain_active_car_count = 2;
            g_gtmain_entry1_model_ptr = 0;
        }
    }

    {
        register int rv __asm__("$2");
        grid_course_sector();
        __asm__ ("" : "=r"(rv));
        grid_sector = rv;
    }

    for (i = 0; i < g_gtmain_active_car_count; i++) {
        int p_s6;
        int flag_bit;
        int tbl_idx;
        int p_s5;
        int p_s1;
        int f18;
        int f1a;
        int p_a2;
        unsigned char *slot_p;
        int entry_offset;
        int spec_offset;
        car = (RaceInitCarSlot *)(g_gtmain_car_slots + i * 3380);

        crt_memset(car, 0, sizeof(RaceInitCarSlot));
        flag_bit = 1;
        entry_offset = i * 76;
        spec_offset = i * 386;
        car->f010 = i;
        car->f020 = -1;
        car->f920 = *(RaceInitCarModel **)(g_gtmain_race_entries + entry_offset + 8);
        car->f924 = *(unsigned short *)(g_gtmain_race_entries + entry_offset + 4);
        car->f926 = *(unsigned short *)(g_gtmain_race_entries + entry_offset + 6);
        car_model_half_extents(car->f920, g_gtmain_car_specs + spec_offset);
        place_car_on_grid(car, *(unsigned char *)(g_gtmain_race_entries + entry_offset + 3), grid_sector);

        switch (i) {
        case 0:
            {
                car->f01c = g_gtmain_replay_primary_input_stream;
                reset_car_buffer(g_gtmain_replay_primary_input_stream, mode);
                slot_p = (unsigned char *)(g_gtmain_player_car_records + 92);
                __asm__ ("" : "=r"(slot_p) : "0"(slot_p));
                tbl_idx = slot_p[0];
                p_s5 = slot_p[1];
                p_s1 = slot_p[2];
                p_s6 = *(unsigned short *)(slot_p - 2);
                f18 = (mode == 1) ? 5 : 2;
                p_a2 = 0;
                f1a = 1;
            }
            break;
        case 1:
            {
                slot_p = (unsigned char *)(g_gtmain_player_car_records + 188);
                __asm__ ("" : "=r"(slot_p) : "0"(slot_p));
                tbl_idx = slot_p[0];
                p_s5 = slot_p[1];
                p_s1 = slot_p[2];
                p_s6 = *(unsigned short *)(slot_p - 2);
                switch (((unsigned char *)g_gtmain_session_settings)[1]) {
                case 2:
                    car->f01c = g_gtmain_replay_ghost_input_stream;
                    reset_car_buffer(g_gtmain_replay_ghost_input_stream, mode);
                    f18 = (mode == 1) ? 5 : 3;
                    p_a2 = 0;
                    f1a = 2;
                    break;
                case 1:
                    car->f01c = g_gtmain_replay_ghost_input_stream;
                    reset_car_buffer(g_gtmain_replay_ghost_input_stream, 1);
                    f18 = 6;
                    p_a2 = 1;
                    f1a = 3;
                    if (g_gtmain_replay_flag_alias == 1 || g_gtmain_fps_mode_alias == 1) {
                        flag_bit = 0;
                    }
                    break;
                case 4:
                    flag_bit = 0;
                    tbl_idx = -4;
                    goto zero_ctrl;
                default:
                    tbl_idx = -2;
                    goto zero_ctrl;
                }
            }
            break;
        default:
            tbl_idx = -2;
        zero_ctrl:
            p_a2 = 0;
            p_s5 = 0;
            p_s1 = 0;
            p_s6 = 0;
            f18 = 0;
            f1a = 0;
            break;
        }

        car->f018 = f18;
        car->f01a = f1a;
        car->f00c |= flag_bit;

        if (tbl_idx >= 0) {
            tbl_idx = k_gtmain_car_init_ctrl_flags[tbl_idx];
        } else {
            tbl_idx = -tbl_idx;
        }

        { int off = i * 76; car->f91c = *(unsigned short *)(g_gtmain_race_entries + off); }
        car_init(
            car->f028,
            g_gtmain_car_specs + i * 386,
            car->f014,
            car->pos.x >> 4,
            car->pos.z >> 4,
            sin_t[car->yaw & 0xfff],
            cos_t[car->yaw & 0xfff],
            tbl_idx,
            p_s5,
            p_a2,
            p_s1
        );

        car->travel_distance = (int)(((long long)p_s6 * 600000) >> 12);

        if (car->f920 != 0) {
            RaceInitModelWheel *wp = car->f920->wheels;
            int j;
            for (j = 0; j < 4; j++, wp++) {
                int w_v1;
                int w_a3;
                int w_a2;
                if ((j & 2) == 0) {
                    w_a3 = car->f640;
                    w_v1 = car->f648;
                    w_a2 = car->front_half_track;
                } else {
                    w_a3 = car->f642;
                    w_v1 = car->f64a;
                    w_a2 = car->rear_half_track;
                }
                if ((j & 1) == 0) {
                    w_a2 = -w_a2;
                }
                {
                    int w_div = (w_v1 << 12) / w_a3;
                    int w_a0 = wp->f04;
                    car->wheels[j].f00 = w_a2;
                    car->wheels[j].f02 = 0;
                    car->wheels[j].f08 = w_a3;
                    car->wheels[j].f04 = w_a0;
                    car->wheels[j].f0a = w_div;
                }
            }
        }

        update_car_render_pose(car);
        car->pos_save = car->pos;
        car->f910 = 0;
        car->f914 = 0;
        car->f918 = 0;
        car->f8ac = -1;
        car->f8ad = -1;
        {
            int tach_spec_offset = i * 386;
            car->f928 = *(unsigned char *)(g_gtmain_car_specs + tach_spec_offset + 49) * 100;
            car->f92a = *(unsigned char *)(g_gtmain_car_specs + tach_spec_offset + 50) * 100;
        }
        init_tachometer(&car->f928);
    }

    init_race_cars();
    load_championship_points();

    for (; i < g_gtmain_total_entrant_slots; i++) {
        car = (RaceInitCarSlot *)(g_gtmain_car_slots + i * 3380);
        crt_memset(car, 0, sizeof(RaceInitCarSlot));
        car->f010 = i;
        { int off = i * 76; car->f91c = *(unsigned short *)(g_gtmain_race_entries + off); }
    }

    sort_race_standings();
}
