#include "mc_request.h"

int mc_wait_idle_gtmenu();

void mc_request_finish(void *req)
{
    mc_wait_idle_gtmenu();
    mc_request_clear_state(req);
}
