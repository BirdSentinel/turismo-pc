/* Releases the movie frame just decoded: one frame fewer queued in the ring. */

#include <sys/types.h>
#include <libapi.h>
#include "movie_ring.h"

void movie_ring_release(MovieRing *ring)
{
    int count;

    EnterCriticalSection();
    count = ring->count;
    if (count != 0) {
        count--;
    }
    ring->count = count;
    ExitCriticalSection();
}
