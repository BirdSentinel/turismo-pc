#include <sys/types.h>
#include <libapi.h>
extern unsigned short g_gtmenu_mc_event_bits;

int mc_poll_events_gtmenu(int mode)
{
    int events;
    do {
        EnterCriticalSection();
        events = g_gtmenu_mc_event_bits;
        g_gtmenu_mc_event_bits = 0;
        ExitCriticalSection();
        switch (mode) {
        default: return events;
        case 1: break;
        case 2: events &= 15; break;
        case 3: events &= 240; break;
        }
    } while (!events);
    return events;
}
