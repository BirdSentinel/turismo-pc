/* Memory card: creates a file of the given number of blocks; 1 on success. */
int mc_open_file_gtos();
int mc_close_file();

int mc_io_create_file(int name, int blocks)
{
    int ok;

    if (mc_open_file_gtos(name, blocks << 0x10 | 0x200) != -1) {
        mc_close_file();
        ok = 1;
    } else {
        ok = 0;
    }
    return ok;
}
