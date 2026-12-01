/* producer: ps1-lift */
extern int g_gtmain_seq_engine_tick_rate;

void seq_set_rate(int tick_rate)
{
    *(short *)&g_gtmain_seq_engine_tick_rate = tick_rate;
}
