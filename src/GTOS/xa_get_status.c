#include <sys/types.h>
#include <libapi.h>
extern int cd_pending_cmd;
int disc_check_step();
int CdControlF();

int xa_get_status(int poll_cd)
{
    int v1;
    unsigned char v2;

    if (disc_check_step() != 0)
        return 3;

    v1 = 2;
    EnterCriticalSection();
    v2 = *(unsigned char *)&cd_pending_cmd;
    switch (v2) {
    case 0:
        v1 = 0;
        break;
    case 0x10:
        if (poll_cd != 0) {
            *(char *)&cd_pending_cmd = 0xf;
            CdControlF(0x10, 0);
        }
        v1 = 1;
        break;
    }
    ExitCriticalSection();
    return v1;
}
