/* Memory card file load: reads a file's whole 8 KB blocks and waits for the card. */
void mc_select_port();
int mc_wait();
int mc_start_read();
static int mc_load_file(int port, char *name, void *buf, int blocks)
{
    mc_select_port(port);
    if (!(mc_wait() == 1 && mc_start_read(name, buf, 0, blocks << 6) != 0)) {
        return 0;
    }
    return (unsigned char)((mc_wait() ^ 1) == 0);
}
asm("\t.globl\tmc_read_blocks\nmc_read_blocks = mc_load_file\n");
