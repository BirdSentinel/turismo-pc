#ifndef GTMENU_SPU_VOICE_H
#define GTMENU_SPU_VOICE_H

struct VolPair {
    short l;
    short r;
};
struct VoiceDesc {
    struct VolPair vol;
    unsigned short pitch;
    unsigned short ssa;
    unsigned int adsr;
    unsigned short length;
    unsigned char prio;
    unsigned char rev;
};
struct Voice {
    unsigned char active;
    unsigned char playing;
    unsigned char keyon;
    unsigned char prio;
    unsigned char lock;
    unsigned char dirty;
    unsigned char trig;
    unsigned char stop;
    union {
        struct VolPair channels;
        unsigned int word;
    } vol;
    unsigned short pitch;
    unsigned short ssa;
    unsigned short adsr1;
    unsigned short adsr2;
    signed char *handle;
    unsigned int age;
    unsigned int timer;
    unsigned int elapsed;
    unsigned char rev;
    unsigned char pad_25[3];
};
struct SpuVoiceState {
    unsigned char last_voice;
    unsigned char reverb_configured;
    unsigned char dirty_rev;
    unsigned char before_rate_padding;
    short rate;
    short scale; /* rate / 60, with 8 fractional bits */
    struct Voice voices[24];
};
extern struct SpuVoiceState g_gtmenu_spu_voice_state;
extern struct Voice g_gtmenu_spu_voices[24];

/* Notes use eight fractional bits per semitone. */
unsigned short spu_note_to_pitch(int note, int base);
void spu_pan_volume(struct VolPair *dst, int vol, int pan);
void gtmenu_voice_play(signed char *handle, struct VoiceDesc *desc);
void spu_silence_voices(void);

#endif
