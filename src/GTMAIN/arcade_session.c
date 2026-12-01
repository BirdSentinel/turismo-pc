#include "pause_menu.h"
#include "arcade_opponents.h"
#include "course_indices.h"

typedef struct {
    unsigned char id;
    unsigned char colour;
    short w[96];
} CarData;

typedef struct {
    char c[9];
} ReplayModeTag;

typedef struct {
    int flag;
    char data[400];
    short ver;
    char name[10];
    short s0;
    short s1;
    char text0[96];
    char text1[96];
    CarData car;
    ReplayModeTag tag;
    unsigned char b815;
    unsigned char mode;
    unsigned char sub;
    unsigned char opt;
    unsigned char carid;
    unsigned char b820;
    unsigned char b821;
    unsigned char b822;
    unsigned char b823;
} SaveHead;

typedef struct {
    unsigned char mode;
    unsigned char sub;
    unsigned char opt;
    unsigned char pad;
    CarData car;
#if defined(VERSION_US) || defined(VERSION_EU)
    char before_save_padding[38];
#else
    char before_save_padding[34];
#endif
    SaveHead save;
} GameState;

extern unsigned char g_gtmain_selectable_lap_counts[];
extern int replay_mode;
extern int frame_rate_mode;
extern int g_gtmain_race_lap_limit;
extern unsigned char g_gtmain_configured_car_count;
extern unsigned char current_course;
extern unsigned char g_gtmain_course_ranking_idx;
extern signed char g_gtmain_player_car_slot_meta[];
extern unsigned char g_gtmain_arcade_2p_lap_index;
extern ReplayModeTag g_gtmain_arcade_replay_tag;
extern char g_gtmain_session_settings[];
extern char g_gtmain_car_param_db_buf[];

#if defined(VERSION_US) || defined(VERSION_EU)
unsigned char g_arcade_tt_pause_menu[] = { 1, PAUSE_ITEM_GHOST, 3, 0 };
unsigned char g_gtmain_selectable_lap_counts[12] = { 1, 2, 3, 5, 7, 10, 15, 20, 30 };
#endif

void init_race_car_specs(char *, int, int, int);
void clear_opponent_lineup(void);
void validate_ghost_replay();
void init_ghost_car_spec(int);
void reset_loaded_cars(void);
int load_race_car_models();
void build_car_tinted_palettes(int);
void reset_loaded_course(void);
void load_course(int);
void load_arcade_records(void);
int arcade_race_result(void);
void load_time_attack_records(int);
int time_attack_result(int);
void clear_battle_times(void);
int battle_result();
int race_and_replay(void);
void select_2p_course(void);
int run_race_loop(void);
void set_pause_menu_items();
void set_race_result_headings(int);
void load_race_sfx_bank(int);
int quick_menu_arcade_hifi(int);
int quick_menu_single_race(int);
int quick_menu_time_attack(int);
int quick_menu_time_attack_start(void);
int quick_menu_2p_battle(int);

void run_arcade_session(void)
{
    int s0;
    int r;

    load_race_sfx_bank(0);
    ((GameState *)g_gtmain_session_settings)->save.tag = g_gtmain_arcade_replay_tag;
    current_course = (unsigned char)g_gtmain_session_settings[4];
    switch ((unsigned char)g_gtmain_session_settings[1]) {
    case 0:
        current_course = find_arcade_course_index(current_course);
        g_gtmain_course_ranking_idx = arcade_course_ranking_index(current_course);
        g_gtmain_configured_car_count = 6;
        setup_arcade_opponents();
        init_race_car_specs(g_gtmain_car_param_db_buf, 1, 0, 3);
        reset_loaded_course();
        set_race_result_headings(0);
    L_c0_retry:
        g_gtmain_player_car_slot_meta[0] = 5;
        reset_loaded_cars();
        s0 = 1;
        *(short *)&g_gtmain_race_lap_limit = 2;
        g_gtmain_configured_car_count = 6;
        g_gtmain_session_settings[2] = 1;
        load_arcade_records();
        if (race_and_replay() != 4) {
            if (arcade_race_result() != 0) {
                break;
            }
        }
    L_c0_menu:
        r = quick_menu_single_race(s0);
        if (r == -1) {
            break;
        }
        if (r != 0) {
            goto L_c0_retry;
        }
        replay_mode = 1;
        run_race_loop();
        goto L_c0_menu;

    case 1:
        current_course = find_arcade_course_index(current_course);
        g_gtmain_course_ranking_idx = arcade_course_ranking_index(current_course);
        *(short *)&g_gtmain_race_lap_limit = 2;
        g_gtmain_configured_car_count = 1;
        validate_ghost_replay();
        clear_opponent_lineup();
        init_race_car_specs(g_gtmain_car_param_db_buf, 1, 1, 3);
        reset_loaded_course();
        set_race_result_headings(0);
#if defined(VERSION_US) || defined(VERSION_EU)
        set_pause_menu_items(g_arcade_tt_pause_menu);
#endif
        load_course(current_course);
        load_race_car_models();
        build_car_tinted_palettes(current_course);
        if (quick_menu_time_attack_start() == -1) {
            break;
        }
    L_c1_retry:
        init_ghost_car_spec(1);
        g_gtmain_player_car_slot_meta[0] = 0;
        load_time_attack_records(0);
        s0 = 1;
        if (race_and_replay() != 4) {
            time_attack_result(0);
        }
    L_c1_menu:
        r = quick_menu_time_attack(s0);
        if (r == -1) {
            break;
        }
        if (r != 0) {
            goto L_c1_retry;
        }
        replay_mode = 1;
        run_race_loop();
        goto L_c1_menu;

    case 2:
        g_gtmain_player_car_slot_meta[0] = 0;
        g_gtmain_player_car_slot_meta[3] = 1;
        select_2p_course();
        g_gtmain_configured_car_count = 2;
        *(short *)&g_gtmain_race_lap_limit = g_gtmain_selectable_lap_counts[g_gtmain_arcade_2p_lap_index];
        clear_opponent_lineup();
        init_race_car_specs(g_gtmain_car_param_db_buf, 1, 2, 3);
        reset_loaded_course();
        set_race_result_headings(0);
    L_c2_retry:
        clear_battle_times();
        s0 = 1;
        if (race_and_replay() != 4) {
            battle_result();
        }
    L_c2_menu:
        r = quick_menu_2p_battle(s0);
        if (r == -1) {
            break;
        }
        if (r != 0) {
            goto L_c2_retry;
        }
        replay_mode = 1;
        run_race_loop();
        goto L_c2_menu;

    case 6:
        frame_rate_mode = 1;
        g_gtmain_session_settings[1] = 1;
        g_gtmain_course_ranking_idx = hifi_course_ranking_index(current_course);
        *(short *)&g_gtmain_race_lap_limit = 2;
        validate_ghost_replay();
        g_gtmain_configured_car_count = 1;
        clear_opponent_lineup();
        init_race_car_specs(g_gtmain_car_param_db_buf, 1, 1, 3);
        reset_loaded_course();
        set_race_result_headings(0);
    L_c6_retry:
        g_gtmain_player_car_slot_meta[0] = 0;
        load_time_attack_records(1);
        s0 = 1;
        if (race_and_replay() != 4) {
            time_attack_result(1);
        }
    L_c6_menu:
        r = quick_menu_arcade_hifi(s0);
        if (r == -1) {
            break;
        }
        if (r != 0) {
            goto L_c6_retry;
        }
        replay_mode = 1;
        run_race_loop();
        goto L_c6_menu;
    }
}
