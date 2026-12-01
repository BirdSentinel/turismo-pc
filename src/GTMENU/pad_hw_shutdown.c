#include <sys/types.h>
#include <libetc.h>

#if defined(VERSION_US) || defined(VERSION_EU)
int pad_port_is_idle(int port);
#endif

void pad_hw_shutdown(void)
{
#if defined(VERSION_US) || defined(VERSION_EU)
    int i;

    do {
        VSync(0);
        for (i = 0; i < 8; i++) {
            if (!pad_port_is_idle(i)) {
                break;
            }
        }
    } while (i != 8);
#endif
    PadStopCom();
}
