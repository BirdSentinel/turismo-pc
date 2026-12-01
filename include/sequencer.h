#ifndef SEQUENCER_H
#define SEQUENCER_H

/* One of the sequencer's 25 playback slots: a note a sequence's track sounds. */
struct Seq;
struct Track;
struct Prog;
struct Sample;

struct SeqSlot {
    struct Seq *seq;
    struct Track *trk;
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

#endif
