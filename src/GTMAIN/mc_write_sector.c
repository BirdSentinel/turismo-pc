/* Memory card sector write on the selected card. */
int mc_wait();
int mc_start_write_sector();
static int mc_write_sector(long sector, unsigned char *buf)
{
    if (!(mc_wait() == 1 && mc_start_write_sector(sector, buf) != 0)) {
        return 0;
    }
    return (unsigned char)((mc_wait() ^ 1) == 0);
}
asm("\t.globl\tmc_write_raw_sector\nmc_write_raw_sector = mc_write_sector\n");
