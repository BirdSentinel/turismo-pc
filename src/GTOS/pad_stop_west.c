#if defined(VERSION_US) || defined(VERSION_EU)
int PadGetState(int port);
int pad_port_is_ready(int port)
{
    int bit = port & 4;

    switch (PadGetState((port ^ bit) | (bit << 2))) {
    case 0:
    case 2:
    case 6:
        return 1;
    default:
        return 0;
    }
}
#endif

#if defined(VERSION_US) || defined(VERSION_EU)
#include <sys/types.h>
#include <libetc.h>
void PadStopCom(void);
int pad_port_is_ready(int port);
void pad_wait_and_stop(void)
{
    int i;

    do {
        VSync(0);
        for (i = 0; i < 8; i++) {
            if (!pad_port_is_ready(i)) {
                break;
            }
        }
    } while (i != 8);
    PadStopCom();
}
#endif
