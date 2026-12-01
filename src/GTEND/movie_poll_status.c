/* Movie playback state: 3 when xa_poll_state(0) is 0, 1 or 2 while the ring is empty
   (2 once the last frame has arrived), else 1 while the MDEC is decoding. */
#include "movie.h"

extern Movie *g_gtend_active_movie_ctx_buf;
int xa_poll_state(int);

int movie_poll_status(void)
{
    Movie *movie = g_gtend_active_movie_ctx_buf;
    MdecSlice *slice = &movie->slice;

    if (xa_poll_state(0) == 0) {
        return 3;
    }
    /* kept: the plain form compiles differently; cause not established */
    if ((unsigned short)movie->ring.count == 0) {
        if (!(movie->ring.flags & MOVIE_RING_END)) {
            return 1;
        }
        return 2;
    }
    return slice->state == 0;
}
