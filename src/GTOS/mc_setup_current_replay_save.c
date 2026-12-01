#include "game_mode.h"

extern int replays;
extern unsigned short g_gtos_replay_hdr_car_id;
extern unsigned short g_gtos_replay_hdr_course_id;
extern unsigned char g_gtos_replay_hdr_game_mode;
extern unsigned char g_gtos_replay_hdr_exec_mode;
extern unsigned char g_gtos_replay_hdr_event_id;
extern unsigned char g_gtos_replay_hdr_test_idx;
extern unsigned char g_gtos_replay_hdr_special_id;
int replay_total_size(void);
void mc_setup_replay_save(int, int, int, int, int, int, int, int, void (*)(void), void (*)(int, int, int, int));

static void mc_setup_current_replay_save(void (*vsync_func)(void), void (*draw_func)(int, int, int, int))
{
    int mode_detail = 0;
    int size = replay_total_size();
    int time = replays;
    int car_id = g_gtos_replay_hdr_car_id;
    int course = g_gtos_replay_hdr_course_id;
    int mode = g_gtos_replay_hdr_game_mode;
    int exec_mode = g_gtos_replay_hdr_exec_mode;

    switch (mode) {
    case GAME_MODE_LICENSE:
        mode_detail = (g_gtos_replay_hdr_event_id << 4) | g_gtos_replay_hdr_test_idx;
        break;
    case GAME_MODE_SPECIAL_EVENT:
        mode_detail = g_gtos_replay_hdr_special_id;
        break;
    case GAME_MODE_CHAMPIONSHIP:
        mode_detail = g_gtos_replay_hdr_event_id;
        break;
    }
    mc_setup_replay_save(size, 0, car_id, course, mode, exec_mode, mode_detail, time, vsync_func, draw_func);
}
