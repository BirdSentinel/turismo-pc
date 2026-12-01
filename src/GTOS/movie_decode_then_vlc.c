/* Movie: starts the MDEC on the frame already run-level decoded, then VLC-decodes
   the next frame, to be shown at x, y. */
#include "movie.h"

extern Movie *g_gtos_mdec_work_ptr;
void movie_decode_frame_gtend();
int movie_vlc_frame();

void movie_decode_then_vlc(int x, int y)
{
    Movie *movie = g_gtos_mdec_work_ptr;
    u_long *rl = movie->rl;

    if (rl != 0) {
        movie_decode_frame_gtend(movie, rl);
    }
    movie_vlc_frame(movie, x, y);
}
