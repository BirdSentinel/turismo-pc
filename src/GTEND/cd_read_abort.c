#include <sys/types.h>
#include <libapi.h>

extern unsigned char g_gtend_cd_pending_req;
extern int g_gtend_cd_cmd_state;
int cd_read_stop_to_idle(void);
int cd_read_can_start(int);

static void cd_read_abort(void)
{
    unsigned char state;
    int value;

    EnterCriticalSection();
    state = *(unsigned char *)&g_gtend_cd_cmd_state;
    if (cd_read_can_start(state) != 0) {
        value = 2;
        if (state == 0) {
            value = 0;
        } else if (state == 6) {
            cd_read_stop_to_idle();
            value = 0;
        }
        g_gtend_cd_pending_req = value;
    }
    ExitCriticalSection();
}
