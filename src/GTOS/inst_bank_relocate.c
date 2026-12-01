#include "inst_bank.h"

/* Relocate the bank pointers and the samples' SPU RAM offsets. */

struct InstBank *inst_bank_relocate(struct InstBank *b, unsigned int spu_addr)
{
    unsigned int delta;
    unsigned int i;

    if (b->magic != 0x54534e49) {
        return 0;
    }
    delta = (unsigned int)b - b->base;
    b->base = (unsigned int)b;
    b->spu_data += delta;
    b->samples = (struct Sample *)((unsigned int)b->samples + delta);
    b->progs = (struct Prog **)((unsigned int)b->progs + delta);
    for (i = 0; i < b->prog_count; i++) {
        b->progs[i] = (struct Prog *)((unsigned int)b->progs[i] + delta);
    }
    if (spu_addr != 0) {
        unsigned int sdelta = spu_addr - b->spu_base;
        b->spu_base = spu_addr;
        for (i = 0; i < b->sample_count; i++) {
            b->samples[i].spu_off += sdelta >> 3;
        }
    }
    return b;
}
