#include "sequencer.h"

extern int seq_initialized;
extern struct {
    void *head;
    unsigned short rate;
    unsigned short vol;
    unsigned char unk8;
    unsigned char pad[15];
    struct SeqSlot slots[25];
} g_gtmain_seq_engine_state;

void *crt_memset(void *dst, int val, int n);
void seq_set_rate(int rate);

void seq_driver_init(void)
{
    int i;
    struct SeqSlot *p;

    if (seq_initialized == 0) {
        crt_memset(&g_gtmain_seq_engine_state, 0, sizeof(g_gtmain_seq_engine_state));
        g_gtmain_seq_engine_state.head = 0;
        g_gtmain_seq_engine_state.vol = 0x3fff;
        g_gtmain_seq_engine_state.unk8 = 0;
        p = g_gtmain_seq_engine_state.slots;
        for (i = 0; i < 25; i++, p++) {
            p->handle = -1;
        }
        seq_set_rate(60);
        seq_initialized = 1;
    }
}
