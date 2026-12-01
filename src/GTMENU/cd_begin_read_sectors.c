/* Start reading size bytes from a disc sector into dst. */
#include "cd_read_async.h"

int cd_set_read_buffer();

void cd_begin_read_sectors(void *dst, int sector, int size)
{
    cd_set_read_buffer(dst, size);
    cd_read_start_sector(sector);
}
