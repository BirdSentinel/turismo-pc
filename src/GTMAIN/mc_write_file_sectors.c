/* Memory card file write: writes whole 128-byte sectors of a file and waits for the card. */
void mc_select_port();
int mc_wait();
int mc_start_write();
static int mc_write_file_sectors(int port, char *name, void *buf, int sector, int count)
{
    mc_select_port(port);
    if (!(mc_wait() == 1 && mc_start_write(name, buf, sector, count) != 0)) {
        return 0;
    }
    return (unsigned char)((mc_wait() ^ 1) == 0);
}
asm("\t.globl\tmc_write_frames\nmc_write_frames = mc_write_file_sectors\n");
