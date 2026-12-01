/* Opens a BIOS event and enables it, with interrupts held off between the two. */
#include <sys/types.h>
#include <libapi.h>

int open_and_enable_event(int desc, int spec, int mode, int func)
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
