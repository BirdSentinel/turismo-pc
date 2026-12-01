/* Memory card request polling. */
#include "mc_request.h"

extern unsigned short g_gtmenu_mc_last_result;
void mc_select_slot(int);
/* kept: the plain form compiles differently; cause not established */
void mc_poll_state_gtmenu(void);

int mc_request_poll(void *req)
{
    MemoryCardRequest *mc = req;
    int state = mc->state;
    int status = 0;

    switch (state) {
    case MC_REQUEST_IDLE:
        break;
    case MC_REQUEST_CHECK:
        mc_select_slot(mc->channel);
        state = MC_REQUEST_WAIT_CHECK;
        /* fall through */
    case MC_REQUEST_WAIT_CHECK:
    case MC_REQUEST_WAIT_READ:
    case MC_REQUEST_WAIT_WRITE:
        mc_poll_state_gtmenu();
        status = g_gtmenu_mc_last_result;
        break;
    }
    mc->state = state;
    mc->status = status;
    return status;
}
