/* Decode a queued movie frame into a run-level buffer. */

#include "movie_ring.h"

void mdec_decode_bitstream(unsigned short *, unsigned short *);
int movie_ring_dequeue(MovieRing *);
void movie_ring_release(MovieRing *);

int movie_decode_frame_gtend(int rec, int x, int y)
{
    unsigned short *frame;
    unsigned short width;
    int rl;
    unsigned short height;
    int other_rl;

    frame = (unsigned short *)movie_ring_dequeue((MovieRing *)rec);
    *(short *)(rec + 0x44) = x;
    *(short *)(rec + 0x46) = y;
    width = frame[2];
    rl = *(int *)(rec + 0x38);
    *(short *)(rec + 0x48) = width;
    height = frame[3];
    other_rl = *(int *)(rec + 0x3c);
    *(int *)(rec + 0x3c) = rl;
    *(int *)(rec + 0x40) = rl;
    *(short *)(rec + 0x4a) = height;
    *(int *)(rec + 0x38) = other_rl;
    mdec_decode_bitstream(frame, (unsigned short *)rl);
    movie_ring_release((MovieRing *)rec);
    return rl;
}
