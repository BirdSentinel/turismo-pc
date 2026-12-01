#include "mc_request.h"

int mc_wait_idle_gtmenu();
int mc_read_blocks();

int mc_request_read(MemoryCardRequest *mc, const char *name, void *buf, int blocks)
{
    short status;

    status = mc_wait_idle_gtmenu();
    mc->status = status;
    if (status != 1) {
        return 2;
    }
    if (mc_read_blocks(name, buf, 0, blocks << 6) == 0) {
        return 1;
    }
    mc->state = MC_REQUEST_WAIT_READ;
    return 0;
}
