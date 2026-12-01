#include "sequence.h"

void seq_unlink(struct GtosSequence *p)
{
    struct GtosSequence *prev = 0;
    struct GtosSequence *q = g_gtos_sequencer.head;
    while (q) {
        if (q == p) {
            if (prev) {
                prev->next = q->next;
            } else {
                g_gtos_sequencer.head = q->next;
            }
            return;
        }
        prev = q;
        q = q->next;
    }
}

#define READ_DELTA(tr) do { int b = *(tr)->ptr++; (tr)->delta = b; if (b & 0x80) { (tr)->delta &= 0x7f; do { b = *(tr)->ptr; (tr)->delta = (b & 0x7f) + ((tr)->delta << 7); (tr)->ptr++; } while (b & 0x80); } } while (0)

void seq_init(struct GtosSequence *s, struct SeqHdr *hdr, struct InstBank *inst)
{
    int i;
    struct GtosSeqTrack *t;

    seq_unlink(s);
    s->next = 0;
    s->vol = hdr->vol;
    s->cur_vol = (g_gtos_sequencer.vol * hdr->vol) >> 14;
    s->inst = inst;
    s->step = 480000000 / (int)g_gtos_sequencer.rate;
    s->acc = s->step;
    s->tempo = hdr->tempo;
    for (i = 0; i < 16; i++) {
        struct GtosSeqTrack *cur = &s->trk[i];
        t = &s->trk[i];
        s->trk[i].ptr = (unsigned char *)hdr->tracks[i];
        READ_DELTA(t);
        cur->vol = 0x4000;
        cur->cur_vol = s->cur_vol;
        cur->pitch = 0;
        cur->pan = 0;
        cur->prog = 0;
        cur->sp = -1;
    }
}
