#include <sys/types.h>
#include <libetc.h>
#if defined(VERSION_US) || defined(VERSION_EU)
int PadGetState(int port);
int pad_port_settled(int port);
#endif
void pad_stop_com(void)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    int i;

    do {
        VSync(0);
        for (i = 0; i < 8; i++) {
            if (!pad_port_settled(i)) {
                break;
            }
        }
    } while (i != 8);
#endif
    PadStopCom();
}
