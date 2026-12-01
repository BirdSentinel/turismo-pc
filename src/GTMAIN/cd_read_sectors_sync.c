/* Synchronous CD sector read: no per-sector callback, failure reported through errno. */
extern int errno;
int cd_set_sector_cb();
void cd_read_start();
int cd_read_wait();

int cd_read_sectors_sync(void *buf, int lba, unsigned int size)
{
    int ret;

    cd_set_sector_cb(0);
    cd_read_start(buf, lba, size);
    if (cd_read_wait() != 0) {
        errno = 5;
        ret = -1;
    } else {
        errno = 0;
        ret = 0;
    }
    return ret;
}
