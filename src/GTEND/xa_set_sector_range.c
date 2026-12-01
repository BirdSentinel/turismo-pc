/* CD stream: set the sectors played, start to end, and the mask of position bits
   xa_check_end takes from start. */
#include <sys/types.h>
#include <libapi.h>
extern int g_gtend_xa_sector_mask;
extern int g_gtend_xa_start_lba;
extern int g_gtend_xa_end_lba;

void xa_set_sector_range(int start, int end, int mask)
{
    EnterCriticalSection();
    g_gtend_xa_start_lba = start;
    g_gtend_xa_end_lba = end;
    g_gtend_xa_sector_mask = mask;
    ExitCriticalSection();
}
