/* Movie playback state: 3 when xa_get_status(0) is 0, 1 or 2 while the ring is empty
   (2 once the last frame has arrived), else 1 while the MDEC is decoding. */
#include "movie.h"

extern Movie *g_gtos_mdec_work_ptr;
int xa_get_status(int);

int movie_poll_status(void)
{
    Movie *movie = g_gtos_mdec_work_ptr;
    MdecSlice *slice = &movie->slice;

    if (xa_get_status(0) == 0) {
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
