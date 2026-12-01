/* MDEC slice decoder: reset the MDEC and ask the slice loop to stop. */
#include "mdec_slice.h"

void DecDCTReset();

void mdec_slice_abort(MdecSlice *m)
{
    DecDCTReset(1);
    m->state = 2;
}
