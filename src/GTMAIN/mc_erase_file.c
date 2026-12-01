/* Memory card file erase on the given port. */
void mc_select_port();
int mc_wait();
int mc_start_erase();
static int mc_erase_file_gtmain(int port, char *name)
{
    mc_select_port(port);
    if (mc_wait() == 1) {
        mc_start_erase(name);
        return (unsigned char)((mc_wait() ^ 1) == 0);
    } else {
        return 0;
    }
}
asm("\t.globl\tmc_delete_file\nmc_delete_file = mc_erase_file_gtmain\n");
