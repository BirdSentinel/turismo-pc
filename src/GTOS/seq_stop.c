#include "sequence.h"

void seq_stop(struct GtosSequence *s)
{
    int i;
    struct GtosSeqSlot *p;
    seq_unlink(s);
    for (i = 0, p = g_gtos_sequencer.slots; i < 25; i++, p++) {
        if (p->seq == s) {
            p->seq = 0;
        }
    }
}
