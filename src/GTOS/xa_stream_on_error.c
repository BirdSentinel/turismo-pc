extern unsigned char cd_pending_cmd;
void disc_check_reset(void);
void xa_stream_finish(void);
void xa_pause_stop(void);

void xa_stream_on_error(unsigned char a0, int a1)
{
    if (a0 != 5) {
        return;
    }
    if (a1 & 0x10) {
        disc_check_reset();
        xa_stream_finish();
    } else if (a1 & 1) {
        if (cd_pending_cmd == 15) {
            cd_pending_cmd = 16;
        } else {
            xa_pause_stop();
        }
    }
}
