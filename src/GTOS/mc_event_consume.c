#include <sys/types.h>
#include <libapi.h>
extern unsigned short g_gtos_mc_event_mask;

int mc_event_consume(int mode)
{
    int result;

    for (;;) {
        EnterCriticalSection();
        result = g_gtos_mc_event_mask;
        g_gtos_mc_event_mask = 0;
        ExitCriticalSection();

        switch (mode) {
        case 1:
            break;
        case 2:
            result &= 0xf;
            break;
        case 3:
            result &= 0xf0;
            break;
        default:
            goto done;
        }
        if (result)
            break;
    }
done:
    return result;
}
