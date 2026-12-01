#ifndef GTMAIN_SOUND_DRIVER_H
#define GTMAIN_SOUND_DRIVER_H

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

void sound_quit(void);
void spu_set_reverb_enabled(int on);
void spu_set_reverb_volume(int left, int right);
void spu_upload_samples(int spu_addr, unsigned char *data, unsigned long size);
/* Notes carry eight fractional bits per semitone; 3072 is one octave. */
unsigned short voice_note_to_pitch(int note, int base);
void voice_pan_volume(struct VolPair *dst, int vol, int pan);
void voice_play(signed char *handle, struct VoiceDesc *param);
void voice_set_volume(signed char *handle, struct VolPair *vol);

#endif
