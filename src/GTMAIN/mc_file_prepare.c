/* Memory-card file parameters for the setting file and for replay and ghost loads and saves. */
#if !defined(VERSION_US) && !defined(VERSION_EU)
#include "gtmain_memcard_data_jp.h"
#endif
#include "game_mode.h"
#include "mcfile.h"
extern int g_gtmain_mc_done_callback;
extern char g_gtmain_menu_work_area[];
extern char g_gtmain_mc_screen_state[] __attribute__((aligned(4)));
asm("\t.comm\tg_gtmain_mc_screen_draw_cb, 4\n\t.comm\ts_g_gtmain_mc_replay_size_field_work, 2\n\t.comm\tgt_g_gtmain_mc_replay_total_time, 4\n");
extern int g_gtmain_mc_screen_draw_cb;
int menu_screen_noop();
int crt_strcpy();
char *strcpy(char *, const char *);

void mc_prepare_setting_file(int vsync_func, int is_load)
{
    struct mc_file *state = (struct mc_file *)g_gtmain_mc_screen_state;

    g_gtmain_mc_done_callback = vsync_func;
    state->buf = g_gtmain_menu_work_area;
    state->blocks = 2;
    state->mode = 2;
    state->is_load = is_load;
#if defined(VERSION_US) || defined(VERSION_EU)
#ifdef VERSION_US
    state->filename = "BASCUS-94194CS";
#else
    state->filename = "BESCES-00984CS";
#endif
    strcpy(state->title, "\xa3\xc7\xa3\xd4\xa1\xa1\xa3\xf3\xa3\xe5\xa3\xf4\xa3\xf4\xa3\xe9\xa3\xee\xa3\xe7\xa1\xa1\xa3\xe4\xa3\xe1\xa3\xf4\xa3\xe1");
#else
    state->filename = "BISCPS-10045CS";
    crt_strcpy(state->title, mc_setting_title);
#endif
    g_gtmain_mc_screen_draw_cb = (int)menu_screen_noop;
}

#include <sys/types.h>
#include <stdio.h>
#if defined(VERSION_US) || defined(VERSION_EU)
#include <string.h>
#endif
extern short s_g_gtmain_mc_replay_size_field_work;
extern char g_gtmain_mc_replay_action_code;
extern char g_gtmain_mc_replay_session_cat;
extern char g_gtmain_mc_replay_course_id;
extern char g_gtmain_mc_replay_event_kind;

void mc_prepare_ghost_load(int vsync_func, int draw_func, int exec_mode, int course, int run_mode)
{
    struct mc_file *state = (struct mc_file *)g_gtmain_mc_screen_state;
    const char *rule;

#if defined(VERSION_US) || defined(VERSION_EU)
    state->draw_func = draw_func;
    state->buf = g_gtmain_menu_work_area;
    state->mode = 1;
    state->is_load = 1;
#ifdef VERSION_EU
    state->filename = "BESCES-00984RT";
#else
    state->filename = "BASCUS-94194RT";
#endif
    strcpy(state->title, "\243\307\243\324\241\241\243\362\243\345\243\360\243\354\243\341\243\371\241\241\243\344\243\341\243\364\243\341");
    g_gtmain_mc_done_callback = vsync_func;
    rule = "==================================================================\n";
    state->blocks = 0;
#else
    g_gtmain_mc_done_callback = vsync_func;
    g_gtmain_mc_screen_draw_cb = draw_func;
    state->buf = g_gtmain_menu_work_area;
    state->mode = 1;
    state->is_load = 1;
    state->filename = "BISCPS-10045RT";
    crt_strcpy(state->title, mc_replay_title);
    rule = "==================================================================\n";
    state->blocks = 0;
#endif
    g_gtmain_mc_replay_action_code = 4;
    s_g_gtmain_mc_replay_size_field_work = 0;
    g_gtmain_mc_replay_course_id = course;
    g_gtmain_mc_replay_session_cat = exec_mode;
    g_gtmain_mc_replay_event_kind = run_mode;
    printf(rule);
    printf(" ---- GHOST LOAD ----\n");
    printf(" target exec mode : %d\n", exec_mode);
    printf(" target run mode  : %d\n", run_mode);
    printf(" target course    : %d\n", course);
    printf(rule);
}

void mc_prepare_replay_load(int vsync_func, int draw_func)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    struct mc_file *state = (struct mc_file *)g_gtmain_mc_screen_state;

    state->draw_func = draw_func;
    state->buf = g_gtmain_menu_work_area;
    state->mode = 1;
    state->is_load = 1;
#ifdef VERSION_EU
    state->filename = "BESCES-00984RT";
#else
    state->filename = "BASCUS-94194RT";
#endif
    strcpy(state->title, "\243\307\243\324\241\241\243\362\243\345\243\360\243\354\243\341\243\371\241\241\243\344\243\341\243\364\243\341");
    g_gtmain_mc_done_callback = vsync_func;
    state->blocks = 0;
#else
    /* kept: through a struct mc_file pointer the draw_func store is scheduled after the buf store */
    g_gtmain_mc_done_callback = vsync_func;
    g_gtmain_mc_screen_draw_cb = draw_func;
    *(char **)g_gtmain_mc_screen_state = g_gtmain_menu_work_area;
    *(char *)(g_gtmain_mc_screen_state + 8) = 1;
    *(char *)(g_gtmain_mc_screen_state + 9) = 1;
    *(char **)(g_gtmain_mc_screen_state + 12) = "BISCPS-10045RT";
    crt_strcpy(g_gtmain_mc_screen_state + 16, mc_replay_title);
    *(int *)(g_gtmain_mc_screen_state + 4) = 0;
#endif
    g_gtmain_mc_replay_action_code = 3;
    s_g_gtmain_mc_replay_size_field_work = 0;
}

extern char g_gtmain_mc_replay_subindex;
extern short g_gtmain_mc_replay_car_id;
extern int gt_g_gtmain_mc_replay_total_time;

#if defined(VERSION_US) || defined(VERSION_EU)
void mc_prepare_replay_save(int replay_size, int replay_op, int car_id, int course, int run_mode, int exec_mode,
                            int mode_detail, int best_time, int vsync_func, int draw_func)
{
    struct mc_file *state = (struct mc_file *)g_gtmain_mc_screen_state;

    state->buf = g_gtmain_menu_work_area;
    state->mode = 1;
    state->is_load = 0;
#ifdef VERSION_EU
    state->filename = "BESCES-00984RT";
#else
    state->filename = "BASCUS-94194RT";
#endif
    state->draw_func = draw_func;
    strcpy(state->title, "\243\307\243\324\241\241\243\362\243\345\243\360\243\354\243\341\243\371\241\241\243\344\243\341\243\364\243\341");
    g_gtmain_mc_done_callback = vsync_func;
    state->blocks = 1;
    state->replay_size = replay_size;
    state->replay_op = replay_op;
    state->exec_mode = exec_mode;
    state->mode_detail = mode_detail;
    state->car_id = car_id;
    state->course = course;
    state->run_mode = run_mode;
    gt_g_gtmain_mc_replay_total_time = best_time;
}
#else
void mc_prepare_replay_save(int replay_size, int replay_op, int car_id, int course, volatile int run_mode_arg,
                            volatile int exec_mode_arg, volatile int mode_detail_arg, volatile int best_time_arg,
                            volatile int vsync_func_arg, volatile int draw_func_arg)
{
    struct mc_file *state = (struct mc_file *)g_gtmain_mc_screen_state;
    /* kept: the plain form compiles differently; cause not established */
    int run_mode, exec_mode, mode_detail, best_time, vsync_func, draw_func;

    state->buf = g_gtmain_menu_work_area;
    run_mode = run_mode_arg;
    exec_mode = exec_mode_arg;
    mode_detail = mode_detail_arg;
    best_time = best_time_arg;
    vsync_func = vsync_func_arg;
    draw_func = draw_func_arg;
    state->mode = 1;
    state->is_load = 0;
    state->filename = "BISCPS-10045RT";
    g_gtmain_mc_screen_draw_cb = draw_func;
    g_gtmain_mc_done_callback = vsync_func;
    crt_strcpy(state->title, mc_replay_title);
    state->blocks = 1;
    s_g_gtmain_mc_replay_size_field_work = replay_size;
    g_gtmain_mc_replay_action_code = replay_op;
    g_gtmain_mc_replay_session_cat = exec_mode;
    g_gtmain_mc_replay_subindex = mode_detail;
    g_gtmain_mc_replay_car_id = car_id;
    g_gtmain_mc_replay_course_id = course;
    g_gtmain_mc_replay_event_kind = run_mode;
    gt_g_gtmain_mc_replay_total_time = best_time;
}
#endif

extern char g_gtmain_replay_primary_buf[];
extern unsigned short g_gtmain_replay_primary_car_id;
extern unsigned short g_gtmain_replay_primary_course_id;
extern unsigned char g_gtmain_replay_primary_event_kind;
extern unsigned char g_gtmain_replay_primary_session_cat;
extern unsigned char g_gtmain_replay_primary_series_class;
extern unsigned char g_gtmain_replay_primary_test_subindex;
extern unsigned char g_gtmain_replay_primary_stage_subkind;
int replay_total_byte_size(void);
void mc_prepare_replay_save(int, int, int, int, int, int, int, int, int, int);

void mc_prepare_current_replay_save(int vsync_func, int draw_func)
{
    int mode_detail = 0;
    int size = replay_total_byte_size();
    int best_time = *(int *)g_gtmain_replay_primary_buf;
    int car_id = g_gtmain_replay_primary_car_id;
    int course = g_gtmain_replay_primary_course_id;
    int game_mode = g_gtmain_replay_primary_event_kind;
    int exec_mode = g_gtmain_replay_primary_session_cat;

    switch (game_mode) {
    case GAME_MODE_LICENSE:
        mode_detail = (g_gtmain_replay_primary_series_class << 4) | g_gtmain_replay_primary_test_subindex;
        break;
    case GAME_MODE_SPECIAL_EVENT:
        mode_detail = g_gtmain_replay_primary_stage_subkind;
        break;
    case GAME_MODE_CHAMPIONSHIP:
        mode_detail = g_gtmain_replay_primary_series_class;
        break;
    }
    mc_prepare_replay_save(size, 0, car_id, course, game_mode, exec_mode, mode_detail, best_time, vsync_func, draw_func);
}

void mc_set_draw_callback(int draw_func)
{
    g_gtmain_mc_screen_draw_cb = draw_func;
}
