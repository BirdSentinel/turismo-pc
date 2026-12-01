extern int replay_mode;
extern int frame_rate_mode;
extern int g_gtmain_race_lap_limit;
extern int g_gtmain_pit_menu_variant;
extern unsigned char g_gtmain_configured_car_count;
extern unsigned char current_course;
extern unsigned char g_gtmain_course_ranking_idx;
extern short g_gtmain_player_car_ids[];
#if defined(VERSION_US) || defined(VERSION_EU)
extern unsigned char g_gtmain_race_finished_flag;
#endif
extern signed char g_gtmain_player_car_slot_meta[];
extern int g_gtmain_game_day_counter;
extern unsigned char g_gtmain_sim_2p_lap_index;
extern char g_gtmain_session_settings[];
extern char g_gtmain_car_param_db_buf[];
extern unsigned char g_gtmain_selectable_lap_counts[];
#if !defined(VERSION_US) && !defined(VERSION_EU)
extern const char *g_gtmain_jp_pause_race_items[];
/* The pointer table lives with the other pause lists. Expose its low half to as. */
#define SET_PAUSE_CHOICES() {     const char **choices;     __asm__("lui %0, %%hi(g_gtmain_jp_pause_race_items)" : "=r"(choices));     __asm__("addiu %0, %0, %%lo(g_gtmain_jp_pause_race_items)" : "=r"(choices) : "0"(choices));     set_pause_menu_items(choices); }
#endif
#if defined(VERSION_US) || defined(VERSION_EU)
/* Course keys precede the dispatch jump table in Western builds. */
extern const char course_n_00n[8];
extern const char course_t_rdn[8];
extern const char course_dcphn[8];
extern const char TRACK_COURSE_LICENSE[12];
static const char TRACK_MAX_SPEED[12] = "maxspeed";
static const char course_speed[8] = "speed";
static const char course_rev_outbahn[12] = "rev_outbahn";
static const char course_rev_circuit[12] = "rev_circuit";
static const char course_rev_highway[12] = "rev_highway";
static const char course_rev_test_in2[16] = "rev_test_in2";
static const char course_rev_autumn[12] = "rev_autumn";
static const char course_rev_mountain[16] = "rev_mountain";
static const char course_rev_shortway[16] = "rev_shortway";
static const char course_rev_short[12] = "rev_short";
static const char course_rev_mini[12] = "rev_mini";
static const char course_rev_testline[16] = "rev_testline";
static const char course_outbahn[8] = "outbahn";
static const char course_circuit[8] = "circuit";
static const char course_highway[8] = "highway";
static const char course_test_in2[12] = "test_in2";
static const char course_autumn[8] = "autumn";
static const char course_mountain[12] = "mountain";
static const char course_shortway[12] = "shortway";
static const char course_short[8] = "short";
static const char course_mini[8] = "mini";
static const char course_testline[12] = "testline";
static const char course_hifi_outbahn[16] = "hifi_outbahn";
static const char course_hifi_highway[16] = "hifi_highway";
static const char course_hifi_shortway[16] = "hifi_shortway";
const char *g_gtmain_special_demo_car_codes[3] = {
    course_dcphn, course_t_rdn, course_n_00n,
};
const char *k_gtmain_course_name_table[22] = {
    course_testline, course_mini, course_short, course_shortway,
    course_mountain, course_autumn, course_test_in2, course_highway,
    course_circuit, course_outbahn, course_rev_testline, course_rev_mini,
    course_rev_short, course_rev_shortway, course_rev_mountain, course_rev_autumn,
    course_rev_test_in2, course_rev_highway, course_rev_circuit, course_rev_outbahn,
    course_speed, 0,
};
const char *k_gtmain_hifi_course_name_table[7] = {
    course_hifi_shortway, course_hifi_highway, course_hifi_outbahn, course_hifi_shortway,
    course_hifi_highway, course_hifi_outbahn, 0,
};
const char *k_gtmain_arcade_course_name_table[10] = {
    course_testline, course_mini, course_short, course_shortway,
    course_mountain, course_autumn, course_test_in2, course_highway,
    course_circuit, course_outbahn,
};
asm("\t.globl g_gtos_cd_ring_ptrs\ng_gtos_cd_ring_ptrs = k_gtmain_course_name_table\n"
    "\t.globl k_gtmain_eu_hifi_course_names\nk_gtmain_eu_hifi_course_names = k_gtmain_hifi_course_name_table\n");
#else
extern char *g_gtmain_special_demo_car_codes[3];
extern const char TRACK_COURSE_LICENSE[12];
static const char TRACK_MAX_SPEED[12] = "maxspeed";
char *k_gtmain_course_name_table[22] = {
    "testline", "mini", "short", "shortway", "mountain", "autumn",
    "test_in2", "highway", "circuit", "outbahn", "rev_testline", "rev_mini",
    "rev_short", "rev_shortway", "rev_mountain", "rev_autumn", "rev_test_in2", "rev_highway",
    "rev_circuit", "rev_outbahn", "speed", 0,
};
char *k_gtmain_hifi_course_name_table[7] = {
    "hifi_shortway", "hifi_highway", "hifi_outbahn", "hifi_shortway", "hifi_highway", "hifi_outbahn",
    0,
};
char *k_gtmain_arcade_course_name_table[] = {
    "testline", "mini", "short", "shortway",
    "mountain", "autumn", "test_in2",
    "highway", "circuit", "outbahn",
};
#endif

void init_race_car_specs(char *, int, int, int);
int garage_add_car();
void clear_opponent_lineup(void);
void validate_ghost_replay();
void init_ghost_car_spec(int);
int load_race_car_models();
void build_car_tinted_palettes(int);
void load_trophy_models();
void load_free_run_records(int);
void store_free_run_record();
void set_speed_test_title(int);
void load_speed_test_best(int);
void store_speed_test_record(int);
void reset_loaded_course(void);
void load_course(int);
void clear_battle_times(void);
int battle_result();
int race_and_replay(void);
void select_2p_course(void);
void update_car_dirt_level(void);
void run_championship_session();
void init_license_test(void);
int license_store_result(void);
int run_race_loop(void);
void set_pause_menu_items(char **);
void set_race_result_headings();
void load_race_sfx_bank(int);
int quick_menu_gt_hifi(int);
int quick_menu_time_trial(int);
int quick_menu_time_trial_start(void);
int quick_menu_2p_battle(int);
int quick_menu_400m(int);
int quick_menu_1000m(int);
int max_speed_menu(int);
int license_result_menu(int, int, int);
int find_course_by_name(int);
void printf(char *, ...);

#if defined(VERSION_US) || defined(VERSION_EU)
/* The pause lists precede the race dispatcher's course tables. */
#define SET_WEST_PAUSE_CHOICES(symbol) { \
    unsigned char *choices; \
    __asm__("lui %0, %%hi(" #symbol ")" : "=r"(choices)); \
    __asm__("addiu %0, %0, %%lo(" #symbol ")" : "=r"(choices) : "0"(choices)); \
    set_pause_menu_items(choices); \
}
#else
char g_gtmain_default_steer_axis_cal[4] = { 0x80, 0x25, 0x78, 0 };
char g_gtmain_default_pedal_axis_cal[4] = { 0, 0xff, 0, 0 };
unsigned char g_gtmain_license_ui_phase = 0;
signed char g_gtmain_license_ui_choice = 0;
signed char license_scroll_repeat = 0;
signed char g_gtmain_license_desc_scroll_row = 0;
signed char g_gtmain_license_desc_scroll_max = 0;
signed char g_gtmain_license_desc_scroll_subpx = 0;
signed char g_gtmain_license_desc_scroll_vel = 0;
signed char license_result = 0;
signed char license_result_medal = 0;
asm("\t.globl\tg_gtmain_license_ui_choice_count\ng_gtmain_license_ui_choice_count = license_scroll_repeat\n"
    "\t.globl\tg_gtmain_license_test_outcome\ng_gtmain_license_test_outcome = license_result\n"
    "\t.globl\tg_gtmain_license_test_trophy\ng_gtmain_license_test_trophy = license_result_medal\n");
#endif
int garage_add_car_west(char *);
void set_pause_menu_items();

void run_gt_mode_session(void)
{
    int mode;
    int s0;
    int s1;
    int s2;
    int r;

    mode = (unsigned char)g_gtmain_session_settings[1];
    *(char *)&g_gtmain_pit_menu_variant = 2;
    if (mode != 4) {
        load_race_sfx_bank(0);
    }

    switch (mode) {
    case 4:
        load_race_sfx_bank(1);
        load_trophy_models();
        clear_opponent_lineup();
    L_arcade_course:
        init_license_test();
    L_arcade_retry:
        s1 = -1;
        s0 = 0;
#if defined(VERSION_US) || defined(VERSION_EU)
        g_gtmain_race_finished_flag = 0;
#endif
        replay_mode = 0;
        g_gtmain_game_day_counter++;
        s2 = -1;
        r = run_race_loop();
        if (r != 4 && r != 6) {
            s1 = license_store_result();
            s2 = s1 >> 24;
            s0 = (s1 >> 16) & 0xff;
            s1 &= 0xffff;
        }
        if ((s0 & 2) != 0) {
            if (
#if defined(VERSION_US) || defined(VERSION_EU)
                garage_add_car_west((char *)g_gtmain_special_demo_car_codes[(unsigned char)g_gtmain_session_settings[4]])
#else
                garage_add_car(g_gtmain_special_demo_car_codes[(unsigned char)g_gtmain_session_settings[4]])
#endif
                != 0) {
                s0 |= 4;
            }
        }
    L_arcade_menu:
        switch (license_result_menu(s1, s2, s0)) {
        case 1:
            goto L_arcade_retry;
        case 2:
            goto L_arcade_course;
        case 0:
            replay_mode = 1;
            s1 = -1;
            run_race_loop();
            s0 = 0;
            s2 = -1;
            goto L_arcade_menu;
        }
        break;

    case 5:
        s1 = (unsigned char)g_gtmain_session_settings[2];
        switch (s1) {
        case 0:
        case 1:
            g_gtmain_configured_car_count = 1;
            *(short *)&g_gtmain_race_lap_limit = 1;
            current_course = find_course_by_name((int)TRACK_COURSE_LICENSE);
            clear_opponent_lineup();
            init_race_car_specs(g_gtmain_car_param_db_buf, 2, 5, 3);
            *(short *)&g_gtmain_session_settings[6] = (unsigned short)g_gtmain_player_car_ids[0];
            set_speed_test_title((unsigned char)g_gtmain_session_settings[2]);
#if defined(VERSION_US) || defined(VERSION_EU)
            SET_WEST_PAUSE_CHOICES(g_gtmain_eu_pause_race_ids);
#else
            SET_PAUSE_CHOICES();
#endif
        L_tc_retry:
            g_gtmain_player_car_slot_meta[0] = 0;
            load_speed_test_best(s1);
#if defined(VERSION_US) || defined(VERSION_EU)
            g_gtmain_race_finished_flag = 0;
#endif
            replay_mode = 0;
            s2 = 1;
            s0 = run_race_loop();
            update_car_dirt_level();
            if (s0 != 4) {
                store_speed_test_record(s1);
            }
        L_tc_menu:
            if (s1 == 0) {
                r = quick_menu_400m(s2);
            } else {
                r = quick_menu_1000m(s2);
            }
            if (r == -1) {
                break;
            }
            if (r != 0) {
                goto L_tc_retry;
            }
            replay_mode = 1;
            run_race_loop();
            goto L_tc_menu;

        case 2:
            g_gtmain_configured_car_count = 1;
            *(short *)&g_gtmain_race_lap_limit = 1;
            current_course = find_course_by_name((int)TRACK_MAX_SPEED);
            clear_opponent_lineup();
            init_race_car_specs(g_gtmain_car_param_db_buf, 2, 5, 3);
            *(short *)&g_gtmain_session_settings[6] = (unsigned short)g_gtmain_player_car_ids[0];
            set_speed_test_title(2);
#if defined(VERSION_US) || defined(VERSION_EU)
            SET_WEST_PAUSE_CHOICES(g_gtmain_eu_pause_race_ids);
#else
            SET_PAUSE_CHOICES();
#endif
        L_ms_retry:
            g_gtmain_player_car_slot_meta[0] = 0;
            load_speed_test_best(2);
#if defined(VERSION_US) || defined(VERSION_EU)
            g_gtmain_race_finished_flag = 0;
#endif
            replay_mode = 0;
            s1 = 1;
            s0 = run_race_loop();
            update_car_dirt_level();
            if (s0 != 4) {
                store_speed_test_record(2);
            }
        L_ms_menu:
            r = max_speed_menu(s1);
            if (r == -1) {
                break;
            }
            if (r != 0) {
                goto L_ms_retry;
            }
            replay_mode = 1;
            run_race_loop();
            goto L_ms_menu;

        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            g_gtmain_session_settings[1] = 3;
            g_gtmain_session_settings[4] = s1 + 12;
            run_championship_session();
            break;

        case 10:
            break;
        }
        break;

    case 3:
        run_championship_session();
        break;

    case 1:
        g_gtmain_course_ranking_idx = (unsigned char)g_gtmain_session_settings[2];
        current_course = find_course_by_name(((int *)k_gtmain_course_name_table)[g_gtmain_course_ranking_idx]);
        *(short *)&g_gtmain_race_lap_limit = 2;
        g_gtmain_configured_car_count = 1;
        validate_ghost_replay();
        clear_opponent_lineup();
        init_race_car_specs(g_gtmain_car_param_db_buf, 2, 1, 3);
        reset_loaded_course();
        set_race_result_headings(0);
        load_course(current_course);
        load_race_car_models();
        build_car_tinted_palettes(current_course);
        if (quick_menu_time_trial_start() == -1) {
            break;
        }
        init_ghost_car_spec(2);
#if defined(VERSION_US) || defined(VERSION_EU)
        SET_WEST_PAUSE_CHOICES(g_gtmain_eu_pause_ghost_ids);
#else
        SET_PAUSE_CHOICES();
#endif
    L_tt_retry:
        g_gtmain_player_car_slot_meta[0] = 0;
        load_free_run_records(0);
        s0 = 1;
        if (race_and_replay() != 4) {
            store_free_run_record(0);
        }
    L_tt_menu:
        r = quick_menu_time_trial(s0);
        if (r == -1) {
            break;
        }
        if (r == 0) {
            replay_mode = 1;
            run_race_loop();
            goto L_tt_menu;
        }
        init_ghost_car_spec(2);
        goto L_tt_retry;

    case 2:
        g_gtmain_course_ranking_idx = (unsigned char)g_gtmain_session_settings[4];
        g_gtmain_player_car_slot_meta[0] = 0;
        g_gtmain_player_car_slot_meta[3] = 1;
        current_course = find_course_by_name(k_gtmain_arcade_course_name_table[g_gtmain_course_ranking_idx]);
        printf("Battle course = %d\n", g_gtmain_course_ranking_idx);
        select_2p_course();
        g_gtmain_configured_car_count = 2;
        *(short *)&g_gtmain_race_lap_limit = g_gtmain_selectable_lap_counts[g_gtmain_sim_2p_lap_index];
        clear_opponent_lineup();
        init_race_car_specs(g_gtmain_car_param_db_buf, 2, 2, 3);
        reset_loaded_course();
        set_race_result_headings(0);
    L_bat_retry:
        clear_battle_times();
        s0 = 1;
        if (race_and_replay() != 4) {
            battle_result();
        }
    L_bat_menu:
        r = quick_menu_2p_battle(s0);
        if (r == -1) {
            break;
        }
        if (r != 0) {
            goto L_bat_retry;
        }
        replay_mode = 1;
        run_race_loop();
        goto L_bat_menu;

    case 6:
        g_gtmain_course_ranking_idx = (unsigned char)g_gtmain_session_settings[2];
        g_gtmain_session_settings[1] = 1;
        frame_rate_mode = 1;
        current_course = find_course_by_name(((int *)k_gtmain_hifi_course_name_table)[g_gtmain_course_ranking_idx]);
        *(short *)&g_gtmain_race_lap_limit = 2;
        validate_ghost_replay();
        g_gtmain_configured_car_count = 1;
        clear_opponent_lineup();
        reset_loaded_course();
        init_race_car_specs(g_gtmain_car_param_db_buf, 2, 1, 3);
        set_race_result_headings(0);
    L_spot_retry:
        g_gtmain_player_car_slot_meta[0] = 0;
        load_free_run_records(1);
        s0 = 1;
        if (race_and_replay() != 4) {
            store_free_run_record(1);
        }
    L_spot_menu:
        r = quick_menu_gt_hifi(s0);
        if (r == -1) {
            break;
        }
        if (r != 0) {
            goto L_spot_retry;
        }
        replay_mode = 1;
        run_race_loop();
        goto L_spot_menu;
    }
}

