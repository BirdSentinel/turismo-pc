#include "xa_stream.h"

extern u_char g_gtmain_xa_track_finished_flag;
extern u_char g_gtmain_cd_active_cmd_state;
extern u_char g_gtmain_xa_filter_file;
extern u_char g_gtmain_xa_filter_channel;
void xa_set_cd_volume_shift(int);

int xa_send_filter(void)
{
    u_char filter[2];

    filter[0] = g_gtmain_xa_filter_file;
    filter[1] = g_gtmain_xa_filter_channel;
    xa_set_cd_volume_shift(0);
    CdControlF(CdlSetfilter, filter);
    g_gtmain_xa_track_finished_flag = 0;
    g_gtmain_cd_active_cmd_state = XA_WAIT_FILTER;
    return XA_WAIT_FILTER;
}
