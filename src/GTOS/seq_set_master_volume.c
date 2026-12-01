#if defined(VERSION_US) || defined(VERSION_EU)
#include "sequence.h"

void seq_set_master_volume(unsigned short vol)
{
    struct GtosSequence *seq;

    g_gtos_sequencer.vol = vol;
    for (seq = g_gtos_sequencer.head; seq != 0; seq = seq->next) {
        seq_update_volume(seq);
    }
}
#endif
