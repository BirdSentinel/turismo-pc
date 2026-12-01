/* Open a kernel event and enable it inside a critical section. */

#include <sys/types.h>
#include <libapi.h>

int event_open_enable(int desc, int spec, int mode, int func)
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
