#include "championship_stage.h"

extern unsigned char g_gtmain_champ_session_flag;
extern int replay_mode;
extern int g_gtmain_pit_menu_variant;
#if defined(VERSION_US) || defined(VERSION_EU)
extern unsigned char g_gtmain_race_finished_flag;
#endif
extern signed char g_gtmain_player_car_slot_meta[];
typedef struct {
    char before_retry_padding[0x6bb5];
    unsigned char retry;
} RaceState;

extern int g_gtmain_player_credits;
extern int g_gtmain_game_day_counter;
extern char g_gtmain_session_settings[];
extern char g_gtmain_car_param_db_buf[];
#if defined(VERSION_US) || defined(VERSION_EU)
unsigned char g_gtmain_eu_pause_race_ids[] = { 1, 2, 3, 0 };
unsigned char g_gtmain_eu_pause_ghost_ids[] = { 1, 7, 2, 3, 0 };
unsigned char g_gtmain_pause_qualify_full_items[] = { 1, 2, 4, 6, 3, 0 };
unsigned char g_gtmain_pause_qualify_skip_items[] = { 1, 6, 3, 0 };
unsigned char g_gtmain_pause_pre_final_items[] = { 1, 2, 5, 3, 0 };
#else
const char g_gtmain_pause_exit[12] = "<GAME EXIT";
const char g_gtmain_pause_pit[8] = "PPIT IN";
const char g_gtmain_pause_continue[12] = " CONTINUE";
const char g_gtmain_pause_skip_qualify[16] = "SSKIP QUALIFY";
const char g_gtmain_pause_start_qualify[16] = ">START QUALIFY";
const char g_gtmain_pause_start_final[16] = ">START FINAL";
const char *g_gtmain_jp_pause_race_items[] = { g_gtmain_pause_continue, g_gtmain_pause_pit, g_gtmain_pause_exit, 0 };
const char *g_gtmain_pause_qualify_full_items[] = {
    g_gtmain_pause_continue, g_gtmain_pause_pit, g_gtmain_pause_start_qualify,
    g_gtmain_pause_skip_qualify, g_gtmain_pause_exit, 0,
};
const char *g_gtmain_pause_qualify_skip_items[] = {
    g_gtmain_pause_continue, g_gtmain_pause_skip_qualify, g_gtmain_pause_exit, 0,
};
const char *g_gtmain_pause_pre_final_items[] = {
    g_gtmain_pause_continue, g_gtmain_pause_pit, g_gtmain_pause_start_final,
    g_gtmain_pause_exit, 0,
};
#endif
void init_race_car_specs(char *, int, int, int);
void setup_car_entries(void);
void clear_championship_points(void);
void reorder_championship_grid(void);
void reset_loaded_cars(void);
int championship_result_theme(void);
void setup_championship_opponents(void);
int championship_has_next_course(void);
void load_gt_event_records(int);
void store_race_record(int);
void award_race_credits(int);
void award_race_prize(void);
int race_and_replay(void);
void update_car_dirt_level(void);
int run_race_loop(void);
void set_pause_menu_items();
void set_race_result_headings(int);
int quick_menu_championship(int, int);
void printf(char *, ...);

void run_championship_session(void)
{
    int result;
    int retry;
    RaceState *state;
    signed char *start;

    g_gtmain_session_settings[5] = 0;
    g_gtmain_champ_session_flag = 0;
    *(char *)&g_gtmain_pit_menu_variant = 0;
    setup_championship_opponents();
    init_race_car_specs(g_gtmain_car_param_db_buf, 2, 3, championship_result_theme());
    clear_championship_points();
    retry = 0;
    state = &g_gtmain_player_credits;
    start = g_gtmain_player_car_slot_meta;
    for (;;) {
        int race = g_gtmain_game_day_counter;
        state->retry = retry;
        start[0] = 0;
        g_gtmain_game_day_counter = race + 1;
        set_pause_menu_items(g_gtmain_pause_qualify_full_items);
        *(char *)&g_gtmain_pit_menu_variant = 0;
        if (setup_championship_stage(CHAMP_STAGE_PIT_MENU))
            break;
        set_race_result_headings(0);
        load_gt_event_records(0);
#if defined(VERSION_US) || defined(VERSION_EU)
        g_gtmain_race_finished_flag = 0;
#endif
        replay_mode = 0;
        result = run_race_loop();
        update_car_dirt_level();
        if (result == 4)
            return;
        if (result != 7) {
            {
                set_pause_menu_items(g_gtmain_pause_qualify_skip_items);
                setup_championship_stage(CHAMP_STAGE_QUALIFY);
                result = race_and_replay();
                update_car_dirt_level();
                if (result == 4)
                    return;
                if (result == 7)
                    goto skip;
                {
                    store_race_record(0);
                    award_race_credits(0);
                    start[0] = start[2];
                }
                goto ready;
            }
        }
        skip:
        g_gtmain_player_car_slot_meta[0] = 5;
    ready:
        reset_loaded_cars();
        reorder_championship_grid();
        printf("Start Position = %d, %d, %d\n", start[0], start[2], start[1]);
        set_pause_menu_items(g_gtmain_pause_pre_final_items);
        *(char *)&g_gtmain_pit_menu_variant = 1;
        setup_championship_stage(CHAMP_STAGE_PIT_MENU);
        set_race_result_headings(1);
        load_gt_event_records(1);
#if defined(VERSION_US) || defined(VERSION_EU)
        g_gtmain_race_finished_flag = 0;
#endif
        replay_mode = 0;
        result = run_race_loop();
        update_car_dirt_level();
        if (result == 4 || result == 7)
            return;
        set_pause_menu_items(0);
        setup_championship_stage(CHAMP_STAGE_FINAL);
        set_race_result_headings(1);
        result = race_and_replay();
        if (result == 4 || result == 7)
            goto stop;
        store_race_record(1);
        award_race_credits(1);
    menu:
        switch (quick_menu_championship(1, championship_has_next_course())) {
        case -1:
        stop:
            update_car_dirt_level();
            return;
        case 0:
            replay_mode = 1;
            run_race_loop();
            goto menu;
        default:
            break;
        }
        ++retry;
        update_car_dirt_level();
        g_gtmain_player_car_slot_meta[0] = 0;
        setup_car_entries();
    }
    award_race_prize();
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
char *g_gtmain_special_demo_car_codes[3] = {
    "dcphn", "t-rdn", "n-00n",
};
const char TRACK_COURSE_LICENSE[12] = "TC_lisence";
#endif
