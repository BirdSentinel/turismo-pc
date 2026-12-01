struct VolPair {
    short l;
    short r;
};
struct VoiceParam {
    struct VolPair vol;
    unsigned short pitch;
    unsigned short ssa;
    unsigned int adsr;
    unsigned short adsr1;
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
    unsigned char unk1;
    unsigned char dirty_rev;
    unsigned char unk3;
    short rate;
    short scale;
    struct Voice voices[24];
} g_gtend_spu_voice_mgr;

int voice_alloc(int prio);
void voice_start(int idx, struct VoiceParam *param);

void voice_play(signed char *handle, struct VoiceParam *param)
{
    int idx = voice_alloc(param->prio);
    if (handle != 0) {
        *handle = idx;
    }
    if (idx >= 0) {
        g_gtend_spu_voice_mgr.voices[idx].active = 1;
        g_gtend_spu_voice_mgr.voices[idx].handle = handle;
        voice_start(idx, param);
    }
}
