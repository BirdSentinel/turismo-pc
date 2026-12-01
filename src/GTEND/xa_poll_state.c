#include <sys/types.h>
#include <libapi.h>

extern int g_gtend_cd_cmd_state;
int cd_probe_poll();
int CdControlF();

int xa_poll_state(int advance_state)
{
    int ret;

    if (cd_probe_poll() != 0) {
        return 3;
    }
    ret = 2;
    EnterCriticalSection();
    switch (*(unsigned char *)&g_gtend_cd_cmd_state) {
    case 0:
        ret = 0;
        break;
    case 0x10:
        if (advance_state != 0) {
            *(char *)&g_gtend_cd_cmd_state = 0xf;
            CdControlF(0x10, 0);
        }
        ret = 1;
        break;
    }
    ExitCriticalSection();
    return ret;
}
