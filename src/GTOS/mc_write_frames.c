/* Memory card file write: writes whole 128-byte frames of a file and waits for the card. */
void mc_select_slot();
int mc_io_wait();
int mc_io_write_start();

int mc_write_frames(int port, char *name, void *buf, int frame, int count)
{
    mc_select_slot(port);
    if (mc_io_wait() != 1 || mc_io_write_start(name, buf, frame, count) == 0) {
        return 0;
    }
    return mc_io_wait() == 1;
}
