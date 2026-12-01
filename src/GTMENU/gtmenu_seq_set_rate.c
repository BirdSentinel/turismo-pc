/* producer: ps1-lift */
extern int g_gtmenu_seq_tick_rate;

void gtmenu_seq_set_rate(int rate)
{
    *(short *)&g_gtmenu_seq_tick_rate = rate;
}
