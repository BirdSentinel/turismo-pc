/* BIOS event registration: opens an event and enables it inside a critical section. */
#include <sys/types.h>
#include <libapi.h>

int bios_open_event(int desc, int spec, int mode, int func)
{
    int event;

    EnterCriticalSection();
    event = OpenEvent(desc, spec, mode, func);
    if (event != -1) {
        EnableEvent(event);
    }
    ExitCriticalSection();
    return event;
}
