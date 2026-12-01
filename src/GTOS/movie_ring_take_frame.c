/* Movie frame ring: takes the next full frame, or 0 when none is ready. */
#include <sys/types.h>
#include <libapi.h>
#include "movie_ring.h"

int movie_ring_take_frame(MovieRing *ring)
{
    int index, count, capacity;
    u_long *frame;

    EnterCriticalSection();
    index = ring->read_index;
    count = ring->count;
    capacity = ring->capacity;
    frame = 0;
    if (count != 0) {
        frame = ring->frames[index];
        index++;
        if (index == capacity)
            index = 0;
        ring->read_index = index;
    }
    ExitCriticalSection();
    return (int)frame;
}
