/* Memory card file save: writes whole 8 KB blocks, creating the file at that size if it cannot be opened. */
void mc_select_slot();
int mc_io_wait();
int mc_io_write_start();
int mc_io_create_file();

int mc_write_blocks(int slot, char *name, void *buf, int blocks)
{
    int sectors;
    int ok;

    mc_select_slot(slot);
    sectors = blocks << 6;
    if (mc_io_wait() != 1) {
        ok = 0;
    } else {
        if (mc_io_write_start(name, buf, 0, sectors) == 0 && (mc_io_create_file(name, blocks) == 0 || mc_io_write_start(name, buf, 0, sectors) == 0)) {
            ok = 0;
        } else {
            ok = (unsigned char)((mc_io_wait() ^ 1) == 0);
        }
    }
    return ok;
}
