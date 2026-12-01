#include <sys/types.h>
#include <libapi.h>

extern unsigned char g_gtmain_cd_active_cmd_state;
int cd_poll_disc_ready();

int cd_check_xa_status(int issue_poll)
{
    int ret;

    if (cd_poll_disc_ready(issue_poll) != 0) {
        return 3;
    }

    ret = 2;
    EnterCriticalSection();
    switch (g_gtmain_cd_active_cmd_state) {
    case 0:
        ret = 0;
        break;
    case 0x10:
        if (issue_poll != 0) {
            g_gtmain_cd_active_cmd_state = 0xf;
            CdControlF(0x10, 0);
        }
        ret = 1;
        break;
    }
    ExitCriticalSection();
    return ret;
}
