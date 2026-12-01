/* MDEC slice decoder: size the slices for a picture of width by height pixels. */
#include "mdec_slice.h"

void mdec_slice_set_size(MdecSlice *m, int width, int height)
{
    int stride;

    width = (width + 15) >> 4;
    height = (height + 15) & -16;
    m->slices = width;
    if (m->is24 == 0) {
        stride = height * 8;
        width = 16;
    } else {
        stride = height * 12;
        width = 24;
    }
    m->w = width;
    m->h = height;
    m->slice_words = stride;
}
