void mc_select_slot();
int mc_wait_idle_gtmenu();
int mc_format_card();
int mc_format_slot(int slot)
{
    int v1;

    mc_select_slot(slot);
    v1 = mc_wait_idle_gtmenu();
    if (!(v1 == 1 || v1 == 5)) {
        return 0;
    }
    mc_format_card();
    return (unsigned char)((mc_wait_idle_gtmenu() ^ 1) == 0);
}
