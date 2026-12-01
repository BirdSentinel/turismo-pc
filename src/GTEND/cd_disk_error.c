#include <sys/types.h>
#include <libcd.h>

extern unsigned char g_gtend_cd_cmd_state;
int cd_on_shell_open(void);
int xa_finish_idle(void);
int xa_pause_to_idle(void);

void cd_disk_error(unsigned char intr, int status)
{
    if (intr != CdlDiskError) {
        return;
    }
    if (status & CdlStatShellOpen) {
        cd_on_shell_open();
        xa_finish_idle();
    } else if (status & CdlStatError) {
        if (g_gtend_cd_cmd_state == 15) {
            g_gtend_cd_cmd_state = 16;
        } else {
            xa_pause_to_idle();
        }
    }
}
