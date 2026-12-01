/* Memory card file save: writes whole 8 KB blocks, creating the file at that size if it cannot be opened. */
void mc_select_port();
int mc_wait();
int mc_start_write();
int mc_create_file();
static int mc_save_file(int port, char *name, void *buf, int blocks)
{
    int sectors;
    int ok;

    mc_select_port(port);
    sectors = blocks << 6;
    if (mc_wait() != 1) {
        ok = 0;
    } else {
        if (mc_start_write(name, buf, 0, sectors) == 0 && (mc_create_file(name, blocks) == 0 || mc_start_write(name, buf, 0, sectors) == 0)) {
            ok = 0;
        } else {
            ok = (unsigned char)((mc_wait() ^ 1) == 0);
        }
    }
    return ok;
}
asm("\t.globl\tmc_write_blocks\nmc_write_blocks = mc_save_file\n");
