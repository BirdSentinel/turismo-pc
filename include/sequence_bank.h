#ifndef SEQUENCE_BANK_H
#define SEQUENCE_BANK_H

#define SEQ_BANK_MAGIC 0x47514553 /* "SEQG" */

struct SeqHdr {
    unsigned short vol;
    unsigned short after_vol_align; /* nothing reads it */
    int tempo;
    unsigned int tracks[16];
};
/* Track addresses are absolute for the bank loaded at base. */
struct SeqBank {
    int magic;
    unsigned int base;
    unsigned int count;
    struct SeqHdr entries[1];
};

struct SeqBank *seq_bank_relocate(struct SeqBank *b);

#endif
