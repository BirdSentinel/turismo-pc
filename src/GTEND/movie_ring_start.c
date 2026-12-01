/* Movie ring: empty the ring of frames, keeping only flag bit 0, and start the
   CD stream. */
#include "movie_ring.h"

int xa_play();

int movie_ring_start(MovieRing *ring)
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
    return xa_play();
}
