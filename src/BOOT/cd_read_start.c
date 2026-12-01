/* Starts reading size bytes from sector lba into dst. */
void cd_read_lba();
int cd_set_read_buf();

void cd_read_start(int dst, int lba, int size)
{
    cd_set_read_buf(dst, size);
    cd_read_lba(lba);
}
