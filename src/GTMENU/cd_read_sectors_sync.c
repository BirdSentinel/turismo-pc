/* CD: read sectors into a buffer and wait for the read; on failure errno is set to 5. */
#include "cd_read_async.h"

extern int errno;
void cd_begin_read_sectors();
int cd_wait_read_done();

int cd_read_sectors_sync(int buf, int sector, int size)
{
    int result;

    cd_read_set_sector_cb(0);
    cd_begin_read_sectors(buf, sector, size);
    if (cd_wait_read_done() != 0) {
        errno = 5;
        result = -1;
    } else {
        errno = 0;
        result = 0;
    }
    return result;
}
