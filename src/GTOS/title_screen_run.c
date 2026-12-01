#include <sys/types.h>
#include <libetc.h>
#include "player_pad.h"

struct OtNode {
    struct OtNode *prev;
    struct OtNode *next;
    int prio;
    int len;
    int *ot[2];
    int *cur;
};

extern int g_gtos_title_cursor_blink_frame;
extern int g_gtos_title_cursor_index;
extern int g_gtos_title_idle_demo_timer;
extern int g_gtos_title_exit_flag;
extern KeyRepeat g_gtos_key_repeat_default;
extern struct OtNode g_gtos_title_ot_node;
extern char g_gtos_title_next_action;
extern char g_gtos_ot_double_buf[];
extern char g_gtos_gpu_pkt_pool0[];
extern char g_gtos_gpu_pkt_pool1[];

void start_demo(void);
void reset_pad(void);
#if defined(VERSION_US) || defined(VERSION_EU)
void play_opening_movie(void);
#endif
void title_load_graphics(void);
void title_blink_cursor(void);
void title_screen_update(void);
int title_screen_done(void);
void ot_init_and_clear();
void prim_buf_init();
void disp_init_mode();
void disp_set_vsync();
int ot_pool_insert();
int frame_loop_exec();
void disp_set_mask(int);
int crt_memset();

void title_screen_run(void)
{
    int state[10];

#if defined(VERSION_US) || defined(VERSION_EU)
retry:
#endif
    g_gtos_key_repeat_default.delay = 30;
    g_gtos_key_repeat_default.repeat = 10;
    ot_init_and_clear(g_gtos_ot_double_buf, g_gtos_ot_double_buf + 0x5000, 0x1400);
    prim_buf_init(g_gtos_gpu_pkt_pool0, g_gtos_gpu_pkt_pool1, 0x10000);
#ifdef VERSION_US
    disp_init_mode(22);
#elif defined(VERSION_EU)
    disp_init_mode(54);
#else
    disp_init_mode(21);
#endif
    crt_memset(state, 0, sizeof(state));
    state[4] = (int)title_blink_cursor;
    state[2] = (int)title_screen_update;
    state[3] = (int)title_screen_done;
    disp_set_vsync(1);
    g_gtos_title_ot_node.prio = 0;
    g_gtos_title_ot_node.len = 0x20;
    ot_pool_insert(&g_gtos_title_ot_node);
    VSync(0);
    disp_set_mask(0);
    title_load_graphics();
    reset_pad();
    g_gtos_title_cursor_index = 0;
    g_gtos_title_cursor_blink_frame = 0;
#ifdef VERSION_US
    g_gtos_title_idle_demo_timer = 30 * 60;
#elif defined(VERSION_EU)
    g_gtos_title_idle_demo_timer = 30 * 50;
#else
    g_gtos_title_idle_demo_timer = 15 * 60;
#endif
    g_gtos_title_exit_flag = 0;
    g_gtos_title_next_action = 0;
    frame_loop_exec(state);
#if defined(VERSION_US) || defined(VERSION_EU)
    if (g_gtos_title_idle_demo_timer == 0) {
        start_demo();
        play_opening_movie();
        goto retry;
    }
#else
    if (g_gtos_title_idle_demo_timer == 0) {
        start_demo();
    }
#endif
}
