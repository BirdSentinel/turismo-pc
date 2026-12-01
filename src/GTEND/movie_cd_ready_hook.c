/* The CD's data-ready hook while a movie plays: reads the sector into the
   frame ring, or while the MDEC decodes sets ring flag 8 and reports whether
   the last frame has arrived. */

#include "movie.h"

extern Movie *g_gtend_active_movie_ctx_buf;
int movie_ring_read_sector();

int movie_cd_ready_hook(void)
{
    Movie *movie = g_gtend_active_movie_ctx_buf;
    unsigned char state = movie->slice.state;
    int flags = movie->ring.flags;
    int result;

    if (state != 0) {
        result = movie_ring_read_sector(&movie->ring);
    } else {
        movie->ring.flags = flags | 8;
        result = (unsigned int)flags >> 2 & 1;
    }
    return result;
}
