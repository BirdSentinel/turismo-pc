/* Memory card file load: reads a file's whole 8 KB blocks and waits for the card. */
void mc_select_slot();
int mc_io_wait();
int mc_io_read_start();

int mc_read_blocks(int slot, char *name, void *buf, int blocks)
{
    mc_select_slot(slot);
    if (!(mc_io_wait() == 1 && mc_io_read_start(name, buf, 0, blocks << 6) != 0)) {
        return 0;
    }
    return (unsigned char)((mc_io_wait() ^ 1) == 0);
}
