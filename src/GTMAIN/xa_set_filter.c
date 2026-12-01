/* XA streaming: the file and channel sent by CdlSetfilter before the stream is read. */
#include <sys/types.h>
extern u_char g_gtmain_xa_filter_file;
extern u_char g_gtmain_xa_filter_channel;

void xa_set_filter(int file, int chan)
{
    g_gtmain_xa_filter_file = file;
    g_gtmain_xa_filter_channel = chan;
}
