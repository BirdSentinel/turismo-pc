#ifndef GTOS_SEQUENCE_H
#define GTOS_SEQUENCE_H

#include "inst_bank.h"
#include "sequence_bank.h"

struct GtosSeqFade {
    unsigned short count;
    short step;
    short dir;
    short err_dec;
    short err_inc;
    short err;
};

struct GtosSeqTrack {
    unsigned char *ptr;
    int delta;
    unsigned short vol;
    unsigned short cur_vol;
    short pitch;
    short after_pitch_gap; /* nothing reads it */
    unsigned char pan;
    unsigned char prog;
    signed char sp;
    unsigned char *loop_ptr[4];
    unsigned char loop_cnt[4];
};

struct GtosSequence {
    struct GtosSequence *next;
    unsigned short vol;
    unsigned short cur_vol;
    int tempo;
    int acc;
    int step;
    unsigned int ticks;
    struct InstBank *inst;
    struct GtosSeqFade fade;
    struct GtosSeqTrack trk[16];
};

struct GtosSeqSlot {
    struct GtosSequence *seq;
    struct GtosSeqTrack *trk;
    struct Prog *prog;
    struct Sample *smpl;
    int gate;
    unsigned short vol;
    short pitch;
    unsigned char note;
    unsigned char vel;
    unsigned char pan;
    signed char handle;
};

struct GtosSequencer {
    struct GtosSequence *head;
    unsigned short rate;
    unsigned short vol;
    unsigned char next_slot;
    unsigned char after_next_slot_align[3]; /* 3 bytes; nothing reads them */
    struct GtosSeqFade fade;
    struct GtosSeqSlot slots[25];
};

extern struct GtosSequencer g_gtos_sequencer;

void seq_note_on(struct GtosSequence *seq, struct GtosSeqTrack *trk, int note, int vel, int dur);
void seq_play_tracks(struct GtosSequence *seq);
void seq_stop(struct GtosSequence *s);
void seq_unlink(struct GtosSequence *p);
void seq_init(struct GtosSequence *s, struct SeqHdr *hdr, struct InstBank *inst);
void seq_start(struct GtosSequence *s);
void seq_update_volume(struct GtosSequence *s);
void seq_fade_init(struct GtosSeqFade *f, int from, int to, int ms);
int seq_fade_step(struct GtosSeqFade *f);
void seq_fade_volume(struct GtosSequence *seq, unsigned short to, int ms);
void seq_fade_master_volume(unsigned short to, int ms);

#endif
