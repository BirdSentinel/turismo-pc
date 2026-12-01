/* The ending: the credits roll over the ending movie in the frame loop until the
   fade-out ends, then the movie stops and its buffers are freed. */
#include "frame_loop.h"
#include "ot_layer.h"

extern unsigned char g_gtend_pad_repeat_cfg[];
extern int g_gtend_ending_done;
extern OtLayer g_gtend_ending_ot_layer;
extern char g_gtend_gpu_packet_pool[];
extern char g_gtend_ot_buffer[];
extern void *g_gtend_movie_ring_bufs[4];
extern void *g_gtend_movie_slice_buf;
extern void *g_gtend_movie_rl_buf;
void credits_layout_build(void);
void credits_reset(void);
void ot_pool_init();
void prim_buf_init();
void disp_set_mode(int);
int cd_probe_poll(void);
void cd_set_speed_mode();
void *heap_alloc(int);
void ending_movie_init(void);
void ending_movie_open(int);
void crt_memset(void *, int, int);
void ending_draw(void);
void ending_update(void);
int ending_is_done(void);
void disp_set_vsync_mode(int);
int ot_layer_add();
int VSync(int);
int disp_set_mask(int);
void clear_screen(void);
void disp_set_bg_color();
void ending_pad_reset(void);
void font_init_alias(int);
void movie_request_stop(void);
void movie_close(void);
void heap_free(void *);
void vsync_wait_50_frames_eu(void);

void ending_run(void)
{
    FrameLoop loop;
    int i;

    credits_layout_build();
    credits_reset();
    g_gtend_pad_repeat_cfg[0] = 30;
    g_gtend_pad_repeat_cfg[1] = 10;
    ot_pool_init(g_gtend_ot_buffer, g_gtend_ot_buffer + 0x80, 32);
    prim_buf_init(g_gtend_gpu_packet_pool, g_gtend_gpu_packet_pool + 0x4000, 0x4000);
#if defined(VERSION_EU)
    disp_set_mode(46);
#elif defined(VERSION_US)
    disp_set_mode(14);
#else
    disp_set_mode(13);
#endif
    while (cd_probe_poll() != 0) {
    }
    cd_set_speed_mode(128);
    for (i = 0; i < 4; i++) {
        g_gtend_movie_ring_bufs[i] = heap_alloc(30240);
    }
    g_gtend_movie_rl_buf = heap_alloc(0x40000);
    g_gtend_movie_slice_buf = heap_alloc(0x14000);
    ending_movie_init();
    ending_movie_open(9);
    crt_memset(&loop, 0, sizeof(loop));
    loop.draw = ending_draw;
    loop.update = ending_update;
    loop.is_done = ending_is_done;
    disp_set_vsync_mode(4);
    g_gtend_ending_ot_layer.priority = 0;
    g_gtend_ending_ot_layer.ot_len = 32;
    ot_layer_add(&g_gtend_ending_ot_layer);
    VSync(0);
    disp_set_mask(0);
    clear_screen();
    disp_set_bg_color(0, 0, 0, 0);
    ending_pad_reset();
    font_init_alias(15);
    g_gtend_ending_done = 0;
    frame_loop_run(&loop);
    movie_request_stop();
    movie_close();
    heap_free(g_gtend_movie_slice_buf);
    heap_free(g_gtend_movie_rl_buf);
    for (i = 0; i < 4; i++) {
        heap_free(g_gtend_movie_ring_bufs[i]);
    }
    vsync_wait_50_frames_eu();
}
