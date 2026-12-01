/* The ending movie: set up the movie player, open the ending's stream and
   tell the display which of the two frame areas holds a finished frame. */
#include "movie.h"

int g_gtend_movie_frame_count = 1;
extern int g_gtend_movie_display_buf;
extern int movie_area;
extern char g_gtend_movie_show_delay;
extern void *g_gtend_movie_ring_bufs[4];
extern Movie g_gtend_movie_work;
extern int g_gtend_movie_slice_buf;
extern int g_gtend_movie_rl_buf;
extern char g_gtend_movie_frame_ready;
extern int g_gtend_movie_vsync;
extern char g_gtend_movie_play[];
extern Movie *g_gtend_active_movie_ctx_buf;
void stream_dat_select_movie();
void movie_init();
void movie_set_ring();
void movie_set_rl_buffers();
void movie_set_slice_buffers();
void movie_start(void);
int VSync();

static void ending_movie_frame_ready(void)
{
    if (++g_gtend_movie_display_buf == 2) {
        g_gtend_movie_display_buf = 0;
    }
    g_gtend_movie_frame_ready = 1;
    g_gtend_movie_frame_count++;
}

void ending_movie_init(void)
{
    int rl;
    int slices;

    g_gtend_movie_play[0] = 0;
    movie_init(&g_gtend_movie_work, 0);
    g_gtend_active_movie_ctx_buf->slice.callback = ending_movie_frame_ready;
    movie_set_ring(4, g_gtend_movie_ring_bufs);
    rl = g_gtend_movie_rl_buf;
    movie_set_rl_buffers(rl, rl + 0x20000);
    slices = g_gtend_movie_slice_buf;
    movie_set_slice_buffers(slices, slices + 0x1400);
}

int ending_movie_ready_frame(void)
{
    if (g_gtend_movie_frame_ready && g_gtend_movie_play[0]) {
        if (g_gtend_movie_show_delay <= 0) {
            return g_gtend_movie_display_buf;
        }
        g_gtend_movie_show_delay--;
        return -1;
    }
    return -1;
}

void ending_movie_open(int movie)
{
    g_gtend_movie_play[0] = 1;
    g_gtend_movie_play[1] = 0xf;
    g_gtend_movie_show_delay = 2;
    g_gtend_movie_frame_ready = 0;
    g_gtend_movie_display_buf = 0;
    movie_area = 1;
    stream_dat_select_movie(movie & 0xff);
    g_gtend_movie_vsync = VSync(-1);
}

void ending_movie_begin(void)
{
    g_gtend_movie_frame_count = 1;
    movie_start();
}
