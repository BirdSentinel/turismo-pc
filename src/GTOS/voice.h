#ifndef GTOS_VOICE_H
#define GTOS_VOICE_H

/* SPU voice pool and playback controls. */

struct SpuVoice {
    unsigned char active;
    unsigned char playing;
    unsigned char keyon;
    unsigned char prio;
    unsigned char lock;
    unsigned char dirty;
    unsigned char trig;
    unsigned char stop;
    union {
        struct {
            short l;
            short r;
        } stereo;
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
};

struct SpuVoicePool {
    unsigned char last_voice;
    unsigned char reverb_configured;
    unsigned char dirty_rev;
    unsigned char before_rate_align;
    short rate;
    short scale; /* rate / 60, with 8 fractional bits */
    struct SpuVoice voices[24];
};

extern int gtos_sound_initialized;
extern struct SpuVoicePool gtos_voice_pool;

void gtos_voice_update(void);
unsigned short note_to_spu_pitch(int note, int base);
void voice_stop_all_if_initialized(void);
void voice_stop_all(void);

#endif
