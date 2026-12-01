/* MDEC slice decoder: reset the MDEC and ask the slice loop to stop. */
#include <sys/types.h>
#include <libpress.h>
#include "mdec_slice.h"

void mdec_slice_stop(MdecSlice *m)
{
    DecDCTReset(1);
    m->state = 2;
}
