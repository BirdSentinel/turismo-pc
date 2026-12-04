#pragma once
struct VolPair {short l,r;};
struct VoiceDesc {
    struct VolPair vol;
    unsigned short pitch,ssa;
    unsigned int adsr;
    unsigned short length;
    unsigned char prio,rev;
};
void native_engine_voice_play(signed char*,struct VoiceDesc*);
void native_engine_voice_set_volume(signed char*,struct VolPair*);
