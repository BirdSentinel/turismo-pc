#include "sequence.h"

/* Maintain the active sequence list and its scaled track volumes. */

static void seq_link(struct GtosSequence *s)
{
    s->next = g_gtos_sequencer.head;
    g_gtos_sequencer.head = s;
}

void seq_update_volume(struct GtosSequence *s)
{
    int i;
    int v;
    struct GtosSeqTrack *t;

    v = (g_gtos_sequencer.vol * s->vol) >> 14;
    s->cur_vol = v;
    for (i = 0, t = s->trk; i < 16; i++, t++) {
        t->cur_vol = ((unsigned int)t->vol * v) >> 14;
    }
}

void seq_start(struct GtosSequence *s)
{
    seq_unlink(s);
    seq_update_volume(s);
    seq_link(s);
}
