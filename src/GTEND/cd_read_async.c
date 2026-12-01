/* Start reading `size` bytes from sector `lba` into `dst` without waiting. */

void cd_read_start();
int cd_read_set_buffer();

void cd_read_async(int dst, int lba, int size)
{
    cd_read_set_buffer(dst, size);
    cd_read_start(lba);
}
