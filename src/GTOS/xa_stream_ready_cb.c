#include <sys/types.h>
#include <libcd.h>

extern int cd_last_intr;
extern unsigned char g_gtos_cd_subrequest_state;
extern int cd_pending_cmd;
extern int g_gtos_cd_sector_callback_2;
extern int g_gtos_cd_last_result_word;
int xa_pause_stop(void);
int xa_check_end(void *);
void xa_stream_on_error(unsigned char, int);

void xa_stream_ready_cb(unsigned char status, unsigned char *result)
{
    unsigned char sector[8];
    int state;
    int resultWord;
    int handled;
    int (*callback)(unsigned char, unsigned char *, unsigned char *);

    *(char *)&cd_last_intr = status;
    resultWord = *(int *)result;
    g_gtos_cd_last_result_word = resultWord;
    if (status != 1) {
        xa_stream_on_error(status, resultWord);
        return;
    }
    CdGetSector(sector, 1);
    callback = (int (*)(unsigned char, unsigned char *, unsigned char *))g_gtos_cd_sector_callback_2;
    state = *(unsigned char *)&cd_pending_cmd;
    handled = 0;
    if (callback != 0) {
        handled = callback(status, result, sector);
        if (handled != 0) {
            g_gtos_cd_subrequest_state = 2;
            if (state == 0x10) {
                xa_pause_stop();
            }
        }
    }
    if (handled == 0) {
        if ((sector[1] & 0x80) == 0 && state == 0x10) {
            xa_check_end(sector);
        }
    }
}
