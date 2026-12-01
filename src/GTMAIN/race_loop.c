#include "pause_menu.h"
extern unsigned char g_gtmain_dbg_race_loop_flag;
extern int g_gtmain_scenario_setup_ptr;
extern int replay_mode;
extern int frame_rate_mode;
extern int g_gtmain_pit_menu_variant;
extern int current_course;
extern int g_gtmain_session_exit_code;
extern int g_gtmain_pause_active;
extern char g_gtmain_session_settings[];
extern int g_gtmain_active_event_kind;
extern int g_gtmain_active_stage_phase;
extern char g_gtmain_car_param_db_buf[0x1060];
asm("\t.extern\tg_gtmain_car_param_db_buf, 4192\n");
void refresh_player_car_spec();
void reset_player_car();
void init_race_state();
void finalize_race_session();
void championship_finish();
int reset_loaded_course();
void load_course();
void init_player_pads();
void init_license_screen_jp();
void init_license_screen_west();
void begin_license_briefing();
void blank_display();
void init_race_buffers();
void init_race_display();
void init_race_music();
void start_race_sound();
void stop_race_sound();
int stop_all_pad_vibration();
void load_race_stage_assets();
void load_race_stage_assets_us();
void load_race_stage_assets_eu();
void init_replay_header();
void commit_replay_times();
void race_update(void);
int race_is_done(void);
void begin_split_screen_frame(void);
void finish_race_frame(void);
void draw_race_frame(void);
void reset_race_timing_state();
void load_smoke_textures(void);
void center_race_labels();
void load_car_banks();
int pit_menu();
int load_carinf_db();
void video_set_bg_color();
void video_set_vsync_interval();
int run_frame_loop();
int run_frame_loop_us();
int run_frame_loop_eu();
int crt_memset();

int run_race_loop(void)
{
    struct { int f0; int f4; int f8; int fc; int f10; char p14[12]; int f20; char f24; char p25[3]; } frame_loop;
    int initialized = 0;
    int result;
    int selection;
    unsigned char mode;
    int option;
    unsigned char flag;

restart:
    g_gtmain_scenario_setup_ptr = (int)&frame_loop;
    crt_memset((int)&frame_loop, 0, sizeof(frame_loop));
    flag = *(unsigned char *)&g_gtmain_dbg_race_loop_flag;
    frame_loop.f10 = (int)draw_race_frame;
    frame_loop.f4 = (int)begin_split_screen_frame;
    frame_loop.f8 = (int)race_update;
    frame_loop.fc = (int)race_is_done;
    frame_loop.f20 = (int)finish_race_frame;
    frame_loop.f24 = flag;
    init_race_buffers();
    result = 3;
    init_race_display();
    init_replay_header();
#if defined(VERSION_US) || defined(VERSION_EU)
    init_license_screen_west();
#else
    init_license_screen_jp();
#endif
#ifdef VERSION_US
    load_race_stage_assets_us();
#elif defined(VERSION_EU)
    load_race_stage_assets_eu();
#else
    load_race_stage_assets();
#endif
    reset_race_timing_state();
    init_race_state();
    begin_license_briefing();
    init_race_music();
    init_player_pads();
    init_pause_menu();
    center_race_labels();
    load_smoke_textures();
    switch (*(unsigned char *)&g_gtmain_active_event_kind) {
    case 1:
    case 5:
        if (initialized || replay_mode)
            goto run;
        option = *(unsigned char *)&g_gtmain_session_settings;
        break;
    case 3:
        option = *(unsigned char *)&g_gtmain_active_stage_phase;
        break;
    default:
        goto run;
    }
    if (option == 2)
        goto select;
run:
    start_race_sound();
    init_race_buffers();
    init_race_display();
    video_set_bg_color(0, 0, 0, 0);
    video_set_vsync_interval(frame_rate_mode);
    *(char *)&g_gtmain_session_exit_code = 0;
    blank_display();
#ifdef VERSION_US
    result = run_frame_loop_us((int)&frame_loop);
#elif defined(VERSION_EU)
    result = run_frame_loop_eu((int)&frame_loop);
#else
    result = run_frame_loop((int)&frame_loop);
#endif
    blank_display();
    stop_race_sound();
    stop_all_pad_vibration();
    if (result != 5)
        goto finish;
select:
    *(char *)&g_gtmain_pause_active = 0;
    initialized = 1;
    reset_loaded_course();
    load_carinf_db((int)g_gtmain_car_param_db_buf);
    selection = pit_menu(*(char *)&g_gtmain_pit_menu_variant);
    switch (selection) {
    case -1:
        result = 7;
        goto finish;
    case 0:
    case 2:
        break;
    case 1:
        result = 3;
        goto finish;
    default:
        result = 4;
        goto finish;
    }
    refresh_player_car_spec();
    load_course(*(unsigned char *)&current_course);
    load_car_banks();
    reset_player_car();
    reset_race_timing_state();
    load_smoke_textures();
    mode = *(unsigned char *)&g_gtmain_active_event_kind;
    if (mode != 1 && mode != 5)
        goto run;
    finalize_race_session();
    goto restart;
finish:
    if (result == 7)
        championship_finish();
    finalize_race_session();
    commit_replay_times();
    return result;
}
