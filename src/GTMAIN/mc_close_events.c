/* Memory-card events: closes the eight events mc_open_events opened. */
#include "mc_events.h"

extern int g_gtmain_mc_event_handles[];
void EnterCriticalSection(void);
void CloseEvent(int);
void ExitCriticalSection(void);

void mc_close_events(void)
{
    int i;
    EnterCriticalSection();
    for (i = 0; i < 8; i++) {
        CloseEvent(g_gtmain_mc_event_handles[i]);
    }
    ExitCriticalSection();
}
