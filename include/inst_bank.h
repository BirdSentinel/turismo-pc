#ifndef INST_BANK_H
#define INST_BANK_H

/* An "INST" sound bank: samples and programs loaded as one block. Its pointers
   hold addresses for a bank at `base` until inst_bank_relocate moves them. */

struct Sample {
    unsigned short spu_off; /* SPU RAM address / 8 */
    short vol;
    unsigned short base_note;
    unsigned short adsr1;
    unsigned char prio;
    unsigned char pan;
    unsigned char rev;
    unsigned char pad;
    unsigned char min_note;
    unsigned char max_note;
    unsigned char bend_down;
    unsigned char bend_up;
    unsigned int adsr2_and_len;
};
struct Prog {
    unsigned char count;
    unsigned char pan;
    short vol;
    unsigned char samples[1];
};
struct InstBank {
    unsigned int magic;
    unsigned int base;
    unsigned int header_size;
    unsigned int spu_base;
    unsigned int spu_data_size;
    unsigned int spu_data;
    unsigned int sample_count;
    struct Sample *samples;
    unsigned int prog_count;
    struct Prog **progs;
};

struct InstBank *inst_bank_relocate(struct InstBank *b, unsigned int spu_addr);

#endif
