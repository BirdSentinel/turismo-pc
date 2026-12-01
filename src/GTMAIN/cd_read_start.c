/* Starts an asynchronous CD read of size bytes from sector lba into dst. */
void cd_read_from_sector();
int cd_set_read_buffer();
void cd_read_start(int dst, int lba, int size)
{
    cd_set_read_buffer(dst, size);
    cd_read_from_sector(lba);
}
