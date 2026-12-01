#include <sys/types.h>
#include <libapi.h>
extern unsigned char g_gtmain_xa_pending_request;
extern int g_gtmain_cd_active_cmd_state;
int cd_read_stop_async(void);
int cd_is_read_state(int);
static void cd_read_cancel(void)
{
    unsigned char state;
    int pending;

    EnterCriticalSection();
    state = *(unsigned char *)&g_gtmain_cd_active_cmd_state;
    if (cd_is_read_state(state) != 0) {
        pending = 2;
        if (state == 0) {
            pending = 0;
        } else if (state == 6) {
            cd_read_stop_async();
            pending = 0;
        }
        g_gtmain_xa_pending_request = pending;
    }
    ExitCriticalSection();
}
