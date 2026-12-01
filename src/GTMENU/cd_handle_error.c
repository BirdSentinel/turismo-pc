/* CD: answers a disc-error interrupt, idling the drive if the shell is open, else stopping it. */
#include <sys/types.h>
#include <libcd.h>
#include "cd_read_async.h"

int cd_set_idle_callbacks();
int cd_stop_to_idle();
void cd_on_lid_open(void);

int cd_handle_error_boot(int intr, int status)
{
    int ret;

    if (intr == CdlDiskError) {
        if ((status & CdlStatShellOpen) != 0) {
            g_gtmenu_cd_error_state = CD_ERR_NO_DISC;
            cd_on_lid_open();
            ret = cd_set_idle_callbacks();
        } else {
            g_gtmenu_cd_error_state = CD_ERR_DISK;
            ret = cd_stop_to_idle();
        }
    } else {
        ret = CdlDiskError;
    }
    return ret;
}
