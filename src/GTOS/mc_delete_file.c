/* Memory card: erases a file on the card in the given slot; 1 when it is gone. */
void mc_select_slot();
int mc_io_wait();
int mc_io_erase_start();

int mc_delete_file(int slot, int name)
{
    mc_select_slot(slot);
    if (mc_io_wait() == 1) {
        mc_io_erase_start(name);
        return mc_io_wait() == 1;
    } else {
        return 0;
    }
}
