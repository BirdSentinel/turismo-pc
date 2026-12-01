/* A CD interrupt a read did not expect: on a disk error, records whether the
   shell was opened and stops the read. Returns the read's next state. */

#include <sys/types.h>
#include <libcd.h>

extern int g_gtend_cd_error_code;
int cd_on_shell_open();
int cd_read_finish_idle();
int cd_read_stop_to_idle();

int cd_read_disk_error(int intr, int status)
{
    int state;

    if (intr == CdlDiskError) {
        if ((status & CdlStatShellOpen) != 0) {
            *(char *)&g_gtend_cd_error_code = 4;
            cd_on_shell_open();
            state = cd_read_finish_idle();
        } else {
            *(char *)&g_gtend_cd_error_code = 2;
            state = cd_read_stop_to_idle();
        }
    } else {
        state = 5;
    }
    return state;
}
