/* Movie: the CD sector callback.  Reads the sector into the ring at once while the MDEC is
   idle, else leaves it pending for the slice decoder; returns 1 once the last frame has arrived. */
#include "movie.h"

extern Movie *g_gtos_mdec_work_ptr;
int movie_ring_push_sector();

int movie_sector_cb(void)
{
    Movie *movie;
    unsigned char state;
    int flags;
    int ret;

    movie = g_gtos_mdec_work_ptr;
    state = movie->slice.state;
    flags = movie->ring.flags;
    if (state != 0) {
        ret = movie_ring_push_sector(&movie->ring);
    } else {
        movie->ring.flags = flags | MOVIE_RING_SECTOR_PENDING;
        ret = (unsigned int)flags >> 2 & 1;
    }
    return ret;
}
