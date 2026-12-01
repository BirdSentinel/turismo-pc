#include "sound_driver.h"

struct Voice {
    unsigned char active;
    unsigned char playing;
    unsigned char keyon;
    unsigned char prio;
    unsigned char lock;
    unsigned char dirty;
    unsigned char trig;
    unsigned char stop;
    short vol_l;
    short vol_r;
    unsigned short pitch;
    unsigned short ssa;
    unsigned short adsr1;
    unsigned short adsr2;
    signed char *handle;
    unsigned int age;
    unsigned int timer;
    unsigned int elapsed;
    unsigned char rev;
    unsigned char pad[3];
};
extern struct {
    unsigned char last_voice;
    unsigned char reverb_configured;
    unsigned char dirty_rev;
    unsigned char unk3;
    short rate;
    short scale;
    struct Voice voices[24];
} g_gtmain_spu_driver_state;

int gtmain_voice_alloc(int prio);
void gtmain_voice_start(int idx, struct VoiceDesc *param);

void voice_play(signed char *handle, struct VoiceDesc *param)
{
    int idx = gtmain_voice_alloc(param->prio);
    if (handle != 0) {
        *handle = idx;
    }
    if (idx >= 0) {
        g_gtmain_spu_driver_state.voices[idx].active = 1;
        g_gtmain_spu_driver_state.voices[idx].handle = handle;
        gtmain_voice_start(idx, param);
    }
}
