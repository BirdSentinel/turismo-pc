/* Memory card: writes one 128-byte sector of the card; 1 on success. */
int mc_io_wait();
int mc_io_raw_write_start();

int mc_write_raw_sector(int block, int buf)
{
    if (mc_io_wait() != 1 || mc_io_raw_write_start(block, buf) == 0) {
        return 0;
    }
    return mc_io_wait() == 1;
}
