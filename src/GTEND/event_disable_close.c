#include <sys/types.h>
#include <libapi.h>

void event_disable_close(int event_desc)
{
    EnterCriticalSection();
    DisableEvent(event_desc);
    CloseEvent(event_desc);
    ExitCriticalSection();
}
