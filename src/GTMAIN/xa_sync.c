#include "xa_stream.h"

extern u_char cd_last_intr;
extern u_char g_gtmain_xa_pending_request;
extern u_char g_gtmain_cd_active_cmd_state;
extern u_char cd_mode[];
extern int g_gtmain_cd_last_status;
extern int g_gtmain_xa_cur_sector;
extern u_char g_gtmain_xa_cd_mode;

void xa_sync_callback(u_char intr, u_char *result)
{
    CdlLOC loc;
    int result_word;
    int state;
    int request;

    cd_last_intr = intr;
    result_word = *(int *)result;
    g_gtmain_cd_last_status = result_word;
    if (intr != CdlComplete) {
        xa_handle_disc_error(intr, result_word);
        return;
    }
    state = g_gtmain_cd_active_cmd_state;
    request = g_gtmain_xa_pending_request;
    if (state != XA_WAIT_READ) {
        g_gtmain_xa_pending_request = XA_REQUEST_NONE;
        switch (request) {
        case XA_REQUEST_RESTART:
            switch (state) {
            case XA_WAIT_STOP_PAUSE:
                state = XA_WAIT_RESTART_PAUSE;
                break;
            case XA_WAIT_GETLOC:
            case XA_READING:
                state = XA_RESTART;
                break;
            }
            break;
        case XA_REQUEST_STOP:
            switch (state) {
            case XA_WAIT_GETLOC:
            case XA_READING:
                state = XA_STOP;
                break;
            default:
                state = XA_WAIT_STOP_PAUSE;
                break;
            }
            break;
        }
    }
    switch (state) {
    case XA_WAIT_STOP_PAUSE:
        state = xa_restore_cd_callbacks();
        break;
    case XA_WAIT_RESTART_PAUSE:
        state = xa_send_filter();
        break;
    case XA_WAIT_FILTER:
        cd_mode[0] = g_gtmain_xa_cd_mode;
        CdControlF(CdlSetmode, cd_mode);
        state = XA_WAIT_MODE;
        break;
    case XA_WAIT_MODE:
        CdControlF(CdlSetloc, (u_char *)CdIntToPos(g_gtmain_xa_cur_sector, &loc));
        state = XA_WAIT_SETLOC;
        break;
    case XA_WAIT_SETLOC:
        CdControlF(CdlReadS, 0);
        state = XA_WAIT_READ;
        break;
    case XA_WAIT_READ:
        if (!(*result & CdlStatRead)) {
            CdControlF(CdlNop, 0);
        } else {
            CdControlF(CdlGetlocL, 0);
            state = XA_WAIT_GETLOC;
        }
        break;
    case XA_WAIT_GETLOC:
        state = gtmain_xa_check_end((CdlLOC *)result);
        break;
    case XA_READING:
        break;
    case XA_RESTART:
        state = xa_pause_for_restart();
        break;
    case XA_STOP:
        state = xa_pause_for_stop();
        break;
    }
    g_gtmain_cd_active_cmd_state = state;
}
