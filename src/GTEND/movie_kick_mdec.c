/* Movie: size the MDEC slice decoder to the frame and start decoding the
   bitstream bs into the frame's place in VRAM. */
#include "movie.h"

void mdec_slice_set_size();
void movie_decode_start();

void movie_kick_mdec(Movie *movie, u_long *bs)
{
    MdecSlice *slice;

    slice = &movie->slice;
    mdec_slice_set_size(slice, movie->w, movie->h);
    movie_decode_start(slice, movie->x, movie->y, bs);
}
