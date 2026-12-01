#include "xa_stream.h"

extern u_char g_gtmain_cd_active_cmd_state;

int xa_pause_for_stop(void)
{
    xa_pause();
    g_gtmain_cd_active_cmd_state = XA_WAIT_STOP_PAUSE;
    return XA_WAIT_STOP_PAUSE;
}
