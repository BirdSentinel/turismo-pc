/* Movie frame ring: empties the ring and restarts the CD stream into it. */
#include "movie_ring.h"

void cd_stream_restart(void);

void movie_ring_reset(MovieRing *ring)
{
    int flags;
    u_long **frames;
    u_long *first;

    flags = ring->flags;
    frames = ring->frames;
    ring->read_index = 0;
    ring->write_index = 0;
    ring->count = 0;
    ring->flags = flags & 1;
    first = *frames;
    ring->frame = 0;
    ring->sector = 0;
    ring->write_ptr = first;
    cd_stream_restart();
}
