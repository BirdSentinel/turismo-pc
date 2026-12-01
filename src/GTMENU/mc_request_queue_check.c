/* Queue a check of the memory card on the given channel. */
#include "mc_request.h"

void mc_request_queue_check(void *req, int channel)
{
    MemoryCardRequest *mc = req;

    mc->channel = channel;
    mc->state = MC_REQUEST_CHECK;
}
