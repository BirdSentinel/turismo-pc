#ifndef MOVIE_H
#define MOVIE_H

#include "movie_ring.h"
#include "mdec_slice.h"

/* A playing movie: the ring CD sectors fill, the MDEC slice decoder, and
   the frame being shown, w by h pixels at x, y. */
typedef struct {
    MovieRing ring;
    MdecSlice slice;
    u_long *rl_buf[2];      /* run-level buffers frames are decoded into */
    u_long *rl;
    short x;
    short y;
    short w;
    short h;
} Movie;

#endif
