#include <sys/types.h>
#include <libapi.h>

extern unsigned char g_gtos_cd_subrequest_state;
extern int cd_pending_cmd;
int cd_read_pause_stop(void);
int cd_is_read_state(int);

void cd_read_stop(void)
{
    unsigned char state;
    int pending;

    EnterCriticalSection();
    state = *(unsigned char *)&cd_pending_cmd;
    if (cd_is_read_state(state) != 0) {
        pending = 2;
        if (state == 0) {
            pending = 0;
        } else if (state == 6) {
            cd_read_pause_stop();
            pending = 0;
        }
        g_gtos_cd_subrequest_state = pending;
    }
    ExitCriticalSection();
}
