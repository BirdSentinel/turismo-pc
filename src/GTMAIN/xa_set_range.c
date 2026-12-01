/* XA streaming: the sector range read and the low sector bits every position keeps from START. */
#include <sys/types.h>
#include <libapi.h>
extern int g_gtmain_xa_sector_mask;
extern int g_gtmain_xa_start_sector;
extern int g_gtmain_xa_end_sector;

void xa_set_range(int start, int end, int mask)
{
    EnterCriticalSection();
    g_gtmain_xa_start_sector = start;
    g_gtmain_xa_end_sector = end;
    g_gtmain_xa_sector_mask = mask;
    ExitCriticalSection();
}
