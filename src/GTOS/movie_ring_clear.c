/* Movie frame ring: zeroes the ring record. */
#include "movie_ring.h"

int crt_memset();

void movie_ring_clear(MovieRing *ring)
{
    crt_memset(ring, 0, sizeof(MovieRing));
}
