/* Blocking CD read: start an asynchronous read and wait for it to finish. */

extern int errno;
int cd_read_set_sector_cb();
void cd_read_async();
int cd_read_wait();

int cd_read_sync(int dst, int lba, int size)
{
    int ret;

    cd_read_set_sector_cb(0);
    cd_read_async(dst, lba, size);
    if (cd_read_wait() != 0) {
        errno = 5;
        ret = -1;
    } else {
        errno = 0;
        ret = 0;
    }
    return ret;
}
