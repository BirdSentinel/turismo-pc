extern int g_gtos_sequencer_rate;

void seq_set_rate(int rate)
{
    *(short *)&g_gtos_sequencer_rate = rate;
}
