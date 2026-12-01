/* Sets the XA stream's first and last sector and its interleave mask. */
#include <sys/types.h>
#include <libapi.h>
extern int g_gtos_xa_interleave_mask;
extern int k_gtmain_footer_backdrop_rect;
extern int g_gtos_xa_track_end_lba;

void xa_stream_set_range(int start, int end, int mask)
{
    EnterCriticalSection();
    k_gtmain_footer_backdrop_rect = start;
    g_gtos_xa_track_end_lba = end;
    g_gtos_xa_interleave_mask = mask;
    ExitCriticalSection();
}
