#include <sys/types.h>
#include <libapi.h>

extern unsigned short g_gtmain_mc_event_flags;

int mc_read_event_flags(int mode)
{
    int status;

    do {
        EnterCriticalSection();
        status = g_gtmain_mc_event_flags;
        g_gtmain_mc_event_flags = 0;
        ExitCriticalSection();
        switch (mode) {
        case 1:
            break;
        case 2:
            status &= 0xf;
            break;
        case 3:
            status &= 0xf0;
            break;
        default:
            goto done;
        }
    } while (status == 0);
done:
    return status;
}
