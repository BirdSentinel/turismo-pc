/* Return a memory card request to its idle state. */
#include "mc_request.h"

void mc_request_clear_state(void *req)
{
    MemoryCardRequest *mc = req;

    mc->state = MC_REQUEST_IDLE;
}
