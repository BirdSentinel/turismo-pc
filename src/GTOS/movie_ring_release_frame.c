/* Movie frame ring: give back the frame last taken, with interrupts disabled. */
#include <sys/types.h>
#include <libapi.h>
#include "movie_ring.h"

void movie_ring_release_frame(MovieRing *ring)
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
