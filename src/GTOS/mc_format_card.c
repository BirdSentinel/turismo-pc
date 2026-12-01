void mc_select_slot();
int mc_io_wait();
int mc_io_format_start();

int mc_format_card(int slot)
{
    int v1;

    mc_select_slot(slot);
    v1 = mc_io_wait();
    if (!(v1 == 1 || v1 == 5)) {
        return 0;
    }
    mc_io_format_start();
    return (unsigned char)((mc_io_wait() ^ 1) == 0);
}
