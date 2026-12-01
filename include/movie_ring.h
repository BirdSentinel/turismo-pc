#ifndef MOVIE_RING_H
#define MOVIE_RING_H

#include <sys/types.h>

/* The ring of movie frame buffers CD sectors fill: sectors are written at
   write_index, frames are taken at read_index, and count frames are full. */
typedef struct {
    int flags;
    short read_index;
    short write_index;
    short count;
    short capacity;
    u_long **frames;
    u_long *write_ptr;
    unsigned int frame;     /* number of the frame being received */
    int sector;             /* next sector expected within that frame */
} MovieRing;

#define MOVIE_RING_SKIP 2   /* drop sectors until a frame's first */
#define MOVIE_RING_END 4    /* the last frame has arrived */
#define MOVIE_RING_SECTOR_PENDING 8 /* a sector waits for the MDEC slice to finish */

#endif
