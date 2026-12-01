#include "sequence.h"

extern int g_gtos_seq_initialized;

void *crt_memset(void *dst, int val, int n);
void seq_set_rate(int rate);

void seq_sys_init(void)
{
    int i;
    struct GtosSeqSlot *p;

    if (g_gtos_seq_initialized == 0) {
        crt_memset(&g_gtos_sequencer, 0, sizeof(g_gtos_sequencer));
        g_gtos_sequencer.head = 0;
        g_gtos_sequencer.vol = 0x3fff;
        g_gtos_sequencer.next_slot = 0;
        p = g_gtos_sequencer.slots;
        for (i = 0; i < 25; i++, p++) {
            p->handle = -1;
        }
        seq_set_rate(60);
        g_gtos_seq_initialized = 1;
    }
}
