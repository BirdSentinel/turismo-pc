#include "ot_pool.h"
#include "display_loop.h"

extern int g_gtmenu_end_screen_ticks;
extern int g_gtmenu_end_screen_ot_slice[];
void model_lod_square_dists(int);
void cd_load_file_retry(char *, void *, int, int);
void upload_tim_default(int, int, void *);
void disp_set_video_mode(int);
void disp_reset_and_apply(void);
void prim_buf_init(void *, void *, int);
void disp_begin_frame(int);
void crt_memset(void *, int, int);
void end_screen_draw();
void end_screen_tick(void);
int end_screen_is_done(void);
void disp_set_vsync_mode(int);
void disp_set_clear_color(int, int, int, int);
void disp_set_mask(int);

#ifdef VERSION_EU
void disp_set_vsync_mode_eu(int);
#endif

static void run_end_screen(char *work_mem)
{
    LoopHooks hooks;
    char *p;

    g_gtmenu_end_screen_ticks = 0;
    model_lod_square_dists(128);
    p = work_mem + 2064;
    cd_load_file_retry("endscrn.tim", p, 0, 0);
    upload_tim_default(0x00ff0280, 640, p);
#ifdef VERSION_EU
    disp_set_video_mode(33);
#else
    disp_set_video_mode(1);
#endif
    disp_reset_and_apply();
    gtmenu_ot_init((u_long *)work_mem, (u_long *)(work_mem + 8), 2);
    prim_buf_init(work_mem + 16, work_mem + 1040, 1024);
    disp_begin_frame(0);
    crt_memset(&hooks, 0, sizeof(hooks));
    hooks.draw = end_screen_draw;
    hooks.tick = end_screen_tick;
    hooks.is_done = end_screen_is_done;
#ifdef VERSION_EU
    disp_set_vsync_mode_eu(1);
#else
    disp_set_vsync_mode(1);
#endif
    disp_set_clear_color(1, 0, 0, 0);
    g_gtmenu_end_screen_ot_slice[0] = 0;
    g_gtmenu_end_screen_ot_slice[1] = 2;
    gtmenu_ot_insert((struct OtNode *)&g_gtmenu_end_screen_ot_slice[-2]);
    disp_set_mask(0);
    run_display_loop(&hooks);
}
