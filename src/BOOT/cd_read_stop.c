#include <sys/types.h>
#include <libapi.h>

extern unsigned char g_boot_cd_pending_cmd;
extern int g_boot_cd_io_state;
int cd_pause_to_stop_boot(void);
int cd_state_can_read_boot(int);

static void cd_read_stop(void)
{
    unsigned char state;
    int pending;

    EnterCriticalSection();
    state = *(unsigned char *)&g_boot_cd_io_state;
    if (cd_state_can_read_boot(state) != 0) {
        pending = 2;
        if (state == 0) {
            pending = 0;
        } else if (state == 6) {
            cd_pause_to_stop_boot();
            pending = 0;
        }
        g_boot_cd_pending_cmd = pending;
    }
    ExitCriticalSection();
}
