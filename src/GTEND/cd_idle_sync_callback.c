/* CdSyncCallback while the CD is idle: record the interrupt and status, and
   report an opened shell. */

#include <sys/types.h>
#include <libcd.h>

extern unsigned char cd_intr;
extern int g_gtend_cd_last_result;
int cd_on_shell_open();

int cd_idle_sync_callback(unsigned char intr, int *result)
{
    int status;

    cd_intr = intr;
    status = *result;
    g_gtend_cd_last_result = status;
    status &= CdlStatShellOpen;
    if (status != 0) {
        status = cd_on_shell_open();
    }
    return status;
}
