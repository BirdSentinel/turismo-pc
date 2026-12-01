/* Memory card format on the given port, when its check status is 1 or 5. */
void mc_select_port();
int mc_wait();
int mc_start_format();
static int mc_format_card_gtmain(int port)
{
    int status;

    mc_select_port(port);
    status = mc_wait();
    if (!(status == 1 || status == 5)) {
        return 0;
    }
    mc_start_format();
    return (unsigned char)((mc_wait() ^ 1) == 0);
}
asm("\t.globl\tmc_format_card\nmc_format_card = mc_format_card_gtmain\n");
