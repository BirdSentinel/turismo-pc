/* Memory card: reads one 128-byte sector of the card; 1 on success. */
int mc_io_wait();
int mc_io_raw_read_start();

int mc_read_raw_sector(int block, int buf)
{
    if (mc_io_wait() != 1 || mc_io_raw_read_start(block, buf) == 0) {
        return 0;
    }
    return mc_io_wait() == 1;
}
