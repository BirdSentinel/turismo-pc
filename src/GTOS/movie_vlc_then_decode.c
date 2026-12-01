/* Movie: VLC-decodes the next frame, to be shown at x, y, then starts the MDEC on it. */
#include "movie.h"

extern Movie *g_gtos_mdec_work_ptr;
void movie_decode_frame_gtend();
int movie_vlc_frame();

void movie_vlc_then_decode(int x, int y)
{
    Movie *movie = g_gtos_mdec_work_ptr;
    int rl;

    rl = movie_vlc_frame(movie, x, y);
    movie_decode_frame_gtend(movie, rl);
}
