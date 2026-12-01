/* Memory card sector read on the selected card. */
int mc_wait();
int mc_start_read_sector();
int mc_read_sector(long sector, unsigned char *buf)
{
    if (!(mc_wait() == 1 && mc_start_read_sector(sector, buf) != 0)) {
        return 0;
    }
    return (unsigned char)((mc_wait() ^ 1) == 0);
}
asm("\t.globl\tmc_read_raw_sector\nmc_read_raw_sector = mc_read_sector\n");
