/* MDEC slice decoder: clear a decoder and mark it idle. */
#include "mdec_slice.h"

int crt_memset();

void mdec_slice_reset(MdecSlice *m)
{
    crt_memset(m, 0, 0x1c);
    m->state = 1;
}
