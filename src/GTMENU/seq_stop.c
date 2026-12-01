/* Remove a sequence from the sequencer and its playback slots. */
#include "sequence.h"

extern struct {
    void *head;
    unsigned short rate;
    unsigned short vol;
    int next_slot;
    unsigned char fade[12];
    struct SeqSlot slots[25];
} g_gtmenu_seq_engine_state;
void seq_stop(struct Seq *seq)
{
    int i;
    struct SeqSlot *p;
    seq_unlink(seq);
    for (i = 0, p = g_gtmenu_seq_engine_state.slots; i < 25; i++, p++) {
        if (p->seq == seq) {
            p->seq = 0;
        }
    }
}
