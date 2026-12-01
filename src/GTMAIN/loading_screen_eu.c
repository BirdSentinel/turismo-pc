#ifdef VERSION_EU
#include <sys/types.h>
#include <libetc.h>
#include "frame_loop.h"

extern int g_gtmain_eu_font_load_countdown;

void load_font_page(int);
int draw_loading_banner(void);
void loading_banner_tick(void);
int loading_banner_done(void);
void video_set_mode(int);
int video_set_disp_mask(int);
void ot_init_buffers(int, int, int);
void prim_buf_init_gtmain(int, int, int);
void video_set_bg_color(unsigned char, unsigned char, unsigned char, unsigned char);
void video_set_vsync_interval(int);
void *crt_memset(void *, int, unsigned int);

void show_loading_screen_eu(void)
{
    FrameLoop config;
    int ot0[32];
    int ot1[32];
    int packet0[2048];
    int packet1[2048];

    ot_init_buffers((int)ot0, (int)ot1, 32);
    prim_buf_init_gtmain((int)packet0, (int)packet1, sizeof(packet0));
    video_set_mode(33);
    crt_memset(&config, 0, sizeof(config));
    config.draw = draw_loading_banner;
    config.update = loading_banner_tick;
    config.is_done = loading_banner_done;
    video_set_vsync_interval(1);
    video_set_bg_color(1, 0, 0, 0);
    VSync(0);
    video_set_disp_mask(0);
    VSync(0);
    load_font_page(5);
    g_gtmain_eu_font_load_countdown = 4;
    run_frame_loop_eu(&config);
}
#endif
