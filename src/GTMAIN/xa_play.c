/* XA streaming: play the set range from its start, restarting a stream already running. */
#include "xa_stream.h"

extern unsigned char g_gtmain_xa_pending_request;
extern unsigned char g_gtmain_cd_active_cmd_state;
extern int g_gtmain_xa_cur_sector;
extern int g_gtmain_xa_start_sector;
int cd_poll_disc_ready(void);
int cd_check_xa_status(int);
void EnterCriticalSection(void);
void ExitCriticalSection(void);

void xa_play(void)
{
    int state;

    if (cd_poll_disc_ready() != 0) {
        return;
    }
    EnterCriticalSection();
    state = g_gtmain_cd_active_cmd_state;
    g_gtmain_xa_cur_sector = g_gtmain_xa_start_sector;
    if (xa_can_start(state) != 0) {
        int req;
        if (state == XA_IDLE) {
            xa_set_cd_callbacks();
            xa_send_filter();
            req = XA_REQUEST_NONE;
        } else {
            cd_check_xa_status(1);
            req = XA_REQUEST_RESTART;
        }
        g_gtmain_xa_pending_request = req;
    }
    ExitCriticalSection();
}
