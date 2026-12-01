/* CD read: sets the destination and size, then starts reading at a sector. */
void cd_read_begin_lba();
int cd_read_set_target();

void cd_read_start(void *buf, int lba, int size)
{
    cd_read_set_target(buf, size);
    cd_read_begin_lba(lba);
}
