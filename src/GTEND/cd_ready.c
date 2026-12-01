#include <sys/types.h>
#include <libcd.h>

extern unsigned char cd_intr;
extern unsigned char g_gtend_cd_pending_req;
extern unsigned char g_gtend_cd_cmd_state;
extern int (*cd_ready_hook)();
extern int g_gtend_cd_last_result;
int xa_pause_to_idle(void);
int xa_check_end(void *);
void cd_disk_error(unsigned char, int);

void cd_ready_callback(unsigned char intr, int *result)
{
    unsigned char buf[8];
    int ret;
    int state;
    int status;

    cd_intr = intr;
    status = *result;
    g_gtend_cd_last_result = status;
    if (intr != CdlDataReady) {
        cd_disk_error(intr, status);
        return;
    }
    CdGetSector(buf, 1);
    state = g_gtend_cd_cmd_state;
    ret = 0;
    if (cd_ready_hook != 0) {
        ret = cd_ready_hook(intr, result, buf);
        if (ret != 0) {
            g_gtend_cd_pending_req = 2;
            if (state == 0x10) {
                xa_pause_to_idle();
            }
        }
    }
    if (ret == 0 && (buf[1] & 0x80) == 0 && state == 0x10) {
        xa_check_end(buf);
    }
}
