/* Blocking CD-ROM sector read: starts the read, waits for it and records the outcome. */
extern int g_crt_cwd_buf;
void cd_read_start();
int cd_set_sector_cb_gtos();
int cd_read_wait();

int cd_read_sync(int buf, int lba, int size)
{
    int ret;

    cd_set_sector_cb_gtos(0);
    cd_read_start(buf, lba, size);
    if (cd_read_wait() != 0) {
        g_crt_cwd_buf = 5;
        ret = -1;
    } else {
        g_crt_cwd_buf = 0;
        ret = 0;
    }
    return ret;
}
