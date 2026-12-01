/* XA streaming: start the stream from the current read position unless it is already reading. */
#include "xa_stream.h"

extern unsigned char g_gtmain_xa_pending_request;
extern unsigned char g_gtmain_cd_active_cmd_state;
int cd_poll_disc_ready(void);
int cd_check_xa_status(int);
void EnterCriticalSection(void);
void ExitCriticalSection(void);

void xa_resume(void)
{
    int state;

    if (cd_poll_disc_ready() != 0) {
        return;
    }
    EnterCriticalSection();
    state = g_gtmain_cd_active_cmd_state;
    if (xa_can_start(state) != 0) {
        int req;
        switch (state) {
        case XA_WAIT_GETLOC:
        case XA_READING:
            req = XA_REQUEST_NONE;
            break;
        case XA_IDLE:
            xa_set_cd_callbacks();
            xa_send_filter();
            req = XA_REQUEST_NONE;
            break;
        default:
            cd_check_xa_status(1);
            req = XA_REQUEST_RESTART;
            break;
        }
        g_gtmain_xa_pending_request = req;
    }
    ExitCriticalSection();
}
