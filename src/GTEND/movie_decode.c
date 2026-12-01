#include <sys/types.h>
#include <libpress.h>
#include "mdec_slice.h"

extern char *g_gtend_movie_slice_buf;

void movie_decode_start(MdecSlice *slice, int x, int y, u_long *bs)
{
    unsigned char is24;
    unsigned short count;
    int last;

    is24 = slice->is24;
    count = slice->slices;
    slice->state = 0;
    slice->slices_left = count;
    if (is24 != 0) {
        slice->x = (x * 3) >> 1;
    } else {
        slice->x = x;
    }
    slice->y = y;
    DecDCTReset(1);
    DecDCTin(bs, is24 & 1);
    last = count - 1;
    DecDCTout((u_long *)(last * 0x1400 + (int)g_gtend_movie_slice_buf), slice->slice_words);
}
