/* Movie: sizes the MDEC slice decoder for the current frame and starts it on run-level data rl. */
#include "movie.h"

void mdec_slice_set_size();
void mdec_slice_start();

void movie_decode_frame_gtend(Movie *movie, int rl)
{
    MdecSlice *slice = &movie->slice;

    mdec_slice_set_size(slice, movie->w, movie->h);
    mdec_slice_start(slice, movie->x, movie->y, rl);
}
