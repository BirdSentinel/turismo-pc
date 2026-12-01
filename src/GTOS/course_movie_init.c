/* Course select: sets up the course preview movie's work area, frame ring and buffers. */
#include <sys/types.h>
#include "movie.h"

extern Movie g_gtos_preview_movie_ctx;
extern char g_gtos_preview_movie_ring_q[];
extern char g_gtos_preview_movie_active;
extern int g_gtos_preview_movie_dct_buf;
extern int g_gtos_preview_movie_rl_buf;
extern Movie *g_gtos_mdec_work_ptr;
void course_movie_frame_done(void);
void movie_init();
void movie_set_ring();
void movie_set_rl_buffers();
void movie_set_slice_buffers();

void course_movie_init(void)
{
    g_gtos_preview_movie_active = 0;
    movie_init(&g_gtos_preview_movie_ctx, 0);
    g_gtos_mdec_work_ptr->slice.callback = course_movie_frame_done;
    movie_set_ring(4, g_gtos_preview_movie_ring_q);
    movie_set_rl_buffers(g_gtos_preview_movie_rl_buf, g_gtos_preview_movie_rl_buf + 0x8000);
    movie_set_slice_buffers(g_gtos_preview_movie_dct_buf, g_gtos_preview_movie_dct_buf + 0xa00);
}
