#if defined(VERSION_US) || defined(VERSION_EU)
/* Western memory-card setups: the file, title and callbacks of a game-data, setting or replay
   save or load, and of loading a replay as a ghost. */
#include <sys/types.h>
#include <stdio.h>
#include <string.h>
#include "memory_card_state.h"

extern char g_gtos_mc_save_area[];
extern int g_gtos_mc_busy_vsync_cb;
/* kept: the plain form compiles differently; cause not established */
asm("\t.comm\tgtos_mc_op_state, 1200\n");

int menu_screen_noop(void);

void mc_setup_game_data(int is_load, void (*vsync_func)(void), void (*draw_func)(int, int, int, int))
{
    gtos_mc_op_state.buf = g_gtos_mc_save_area;
    gtos_mc_op_state.blocks = 5;
    gtos_mc_op_state.mode = 0;
    gtos_mc_op_state.is_load = is_load;
#ifdef VERSION_US
    gtos_mc_op_state.filename = "BASCUS-94194GT";
#else
    gtos_mc_op_state.filename = "BESCES-00984GT";
#endif
    strcpy(gtos_mc_op_state.title,
           "\xa3\xc7\xa3\xd4\xa1\xa1\xa3\xe7\xa3\xe1\xa3\xed\xa3\xe5\xa1\xa1\xa3\xe4\xa3\xe1\xa3\xf4\xa3\xe1");
    gtos_mc_op_state.draw_func = (int)draw_func;
    g_gtos_mc_busy_vsync_cb = (int)vsync_func;
}

void mc_setup_setting(void (*vsync_func)(void), int is_load)
{
    gtos_mc_op_state.buf = g_gtos_mc_save_area;
    gtos_mc_op_state.blocks = 2;
    gtos_mc_op_state.mode = 2;
    gtos_mc_op_state.is_load = is_load;
#ifdef VERSION_US
    gtos_mc_op_state.filename = "BASCUS-94194CS";
#else
    gtos_mc_op_state.filename = "BESCES-00984CS";
#endif
    strcpy(gtos_mc_op_state.title,
           "\xa3\xc7\xa3\xd4\xa1\xa1\xa3\xf3\xa3\xe5\xa3\xf4\xa3\xf4\xa3\xe9\xa3\xee\xa3\xe7\xa1\xa1\xa3\xe4\xa3\xe1\xa3\xf4\xa3\xe1");
    g_gtos_mc_busy_vsync_cb = (int)vsync_func;
    gtos_mc_op_state.draw_func = (int)menu_screen_noop;
}

void mc_setup_ghost_load(void (*vsync_func)(void), void (*draw_func)(int, int, int, int), int exec_mode,
                         int course, int run_mode)
{
    const char *rule;

    gtos_mc_op_state.buf = g_gtos_mc_save_area;
    gtos_mc_op_state.mode = 1;
    gtos_mc_op_state.is_load = 1;
    gtos_mc_op_state.draw_func = (int)draw_func;
#ifdef VERSION_US
    gtos_mc_op_state.filename = "BASCUS-94194RT";
#else
    gtos_mc_op_state.filename = "BESCES-00984RT";
#endif
    strcpy(gtos_mc_op_state.title,
           "\xa3\xc7\xa3\xd4\xa1\xa1\xa3\xf2\xa3\xe5\xa3\xf0\xa3\xec\xa3\xe1\xa3\xf9\xa1\xa1\xa3\xe4\xa3\xe1\xa3\xf4\xa3\xe1");
    rule = "==================================================================\n";
    g_gtos_mc_busy_vsync_cb = (int)vsync_func;
    gtos_mc_op_state.blocks = 0;
    gtos_mc_op_state.replay_op = 4;
    gtos_mc_op_state.replay_size_or_slot = 0;
    gtos_mc_op_state.course = course;
    gtos_mc_op_state.exec_mode = exec_mode;
    gtos_mc_op_state.run_mode = run_mode;
    printf(rule);
    printf(" ---- GHOST LOAD ----\n");
    printf(" target exec mode : %d\n", exec_mode);
    printf(" target run mode  : %d\n", run_mode);
    printf(" target course    : %d\n", course);
    printf(rule);
}

void mc_setup_replay_load(void (*vsync_func)(void), void (*draw_func)(int, int, int, int))
{
    gtos_mc_op_state.buf = g_gtos_mc_save_area;
    gtos_mc_op_state.mode = 1;
    gtos_mc_op_state.is_load = 1;
    gtos_mc_op_state.draw_func = (int)draw_func;
#ifdef VERSION_US
    gtos_mc_op_state.filename = "BASCUS-94194RT";
#else
    gtos_mc_op_state.filename = "BESCES-00984RT";
#endif
    strcpy(gtos_mc_op_state.title,
           "\xa3\xc7\xa3\xd4\xa1\xa1\xa3\xf2\xa3\xe5\xa3\xf0\xa3\xec\xa3\xe1\xa3\xf9\xa1\xa1\xa3\xe4\xa3\xe1\xa3\xf4\xa3\xe1");
    g_gtos_mc_busy_vsync_cb = (int)vsync_func;
    gtos_mc_op_state.blocks = 0;
    gtos_mc_op_state.replay_op = 3;
    gtos_mc_op_state.replay_size_or_slot = 0;
}

void mc_setup_replay_save(int size, int replay_op, int car_id, int course, int run_mode, int exec_mode,
                          int mode_detail, int time, void (*vsync_func)(void),
                          void (*draw_func)(int, int, int, int))
{
    gtos_mc_op_state.buf = g_gtos_mc_save_area;
    gtos_mc_op_state.mode = 1;
    gtos_mc_op_state.is_load = 0;
#ifdef VERSION_US
    gtos_mc_op_state.filename = "BASCUS-94194RT";
#else
    gtos_mc_op_state.filename = "BESCES-00984RT";
#endif
    gtos_mc_op_state.draw_func = (int)draw_func;
    strcpy(gtos_mc_op_state.title,
           "\xa3\xc7\xa3\xd4\xa1\xa1\xa3\xf2\xa3\xe5\xa3\xf0\xa3\xec\xa3\xe1\xa3\xf9\xa1\xa1\xa3\xe4\xa3\xe1\xa3\xf4\xa3\xe1");
    g_gtos_mc_busy_vsync_cb = (int)vsync_func;
    gtos_mc_op_state.blocks = 1;
    gtos_mc_op_state.replay_size_or_slot = size;
    gtos_mc_op_state.replay_op = replay_op;
    gtos_mc_op_state.exec_mode = exec_mode;
    gtos_mc_op_state.mode_detail = mode_detail;
    gtos_mc_op_state.car_id = car_id;
    gtos_mc_op_state.course = course;
    gtos_mc_op_state.run_mode = run_mode;
    gtos_mc_op_state.time = time;
}
#endif
