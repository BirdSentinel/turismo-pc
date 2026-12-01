/* CD sync callback while idle: keeps the interrupt and status, and runs the
   lid-open handling when the status shows the shell open. */
#include <sys/types.h>
#include <libcd.h>
#include "cd_read_async.h"

void cd_on_lid_open(void);

void cd_idle_sync_cb(unsigned char intr, int *result)
{
    int status;

    g_gtmenu_cd_last_intr_status = intr;
    status = *result;
    g_gtmenu_cd_last_status_word = status;
    if (status & CdlStatShellOpen) {
        cd_on_lid_open();
    }
}
