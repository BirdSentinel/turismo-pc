#include "sequence_bank.h"

/* Track pointers are absolute addresses for the bank at its old base. */

struct SeqBank *seq_bank_relocate(struct SeqBank *b)
{
    unsigned int delta;
    unsigned int i;
    int j;

    if (b->magic != SEQ_BANK_MAGIC) {
        return 0;
    }
    delta = (unsigned int)b - b->base;
    b->base = (unsigned int)b;
    for (i = 0; i < b->count; i++) {
        for (j = 0; j < 16; j++) {
            if (b->entries[i].tracks[j] != 0) {
                *(unsigned char **)&b->entries[i].tracks[j] += delta;
            }
        }
    }
    return b;
}
