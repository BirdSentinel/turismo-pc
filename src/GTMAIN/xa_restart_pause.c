#include "xa_stream.h"

extern u_char g_gtmain_cd_active_cmd_state;

int xa_pause_for_restart(void)
{
    xa_pause();
    g_gtmain_cd_active_cmd_state = XA_WAIT_RESTART_PAUSE;
    return XA_WAIT_RESTART_PAUSE;
}
