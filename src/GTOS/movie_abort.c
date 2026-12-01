/* Stops the playing movie: its MDEC slice decoding and its XA audio. */
#include <sys/types.h>
#include "movie.h"

extern Movie *g_gtos_mdec_work_ptr;
void mdec_slice_abort(MdecSlice *);
int xa_stream_request_stop();

void movie_abort(void)
{
    mdec_slice_abort(&g_gtos_mdec_work_ptr->slice);
    xa_stream_request_stop();
}
