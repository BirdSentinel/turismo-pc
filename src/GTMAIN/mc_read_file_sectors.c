/* Memory card file read: reads whole 128-byte sectors of a file and waits for the card. */
void mc_select_port();
int mc_wait();
int mc_start_read();
static int mc_read_file_sectors(int port, char *name, void *buf, int sector, int count)
{
    mc_select_port(port);
    if (!(mc_wait() == 1 && mc_start_read(name, buf, sector, count) != 0)) {
        return 0;
    }
    return (unsigned char)((mc_wait() ^ 1) == 0);
}
asm("\t.globl\tmc_read_frames\nmc_read_frames = mc_read_file_sectors\n");
