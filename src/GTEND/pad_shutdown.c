#include <sys/types.h>
#include <libetc.h>

void PadStopCom(void);

#if defined(VERSION_US) || defined(VERSION_EU)
int PadGetState(int port);

/* Whether one of the eight controller ports has settled: nothing connected, or a state libpad stays in. */
int pad_port_is_settled(int port)
{
    int tap = port & 4;

    port ^= tap;
    port |= tap << 2;
    switch (PadGetState(port)) {
    case 0:
    case 2:
    case 6:
        return 1;
    }
    return 0;
}
#endif

void pad_shutdown(void)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    int i;

    do {
        VSync(0);
        for (i = 0; i < 8; i++) {
            if (!pad_port_is_settled(i)) {
                break;
            }
        }
    } while (i != 8);
#endif
    PadStopCom();
}
