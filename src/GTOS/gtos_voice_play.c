#include "voice.h"

/* Priority-based voice allocation and queued key-on. */

struct VoiceDesc {
    unsigned char pad[14];
    unsigned char prio;
    unsigned char flags;
};

int gtos_voice_alloc(int prio);
void gtos_voice_start(int idx, struct VoiceDesc *desc);

void gtos_voice_play(signed char *handle, struct VoiceDesc *desc)
{
    int idx = gtos_voice_alloc(desc->prio);
    if (handle != 0) {
        *handle = idx;
    }
    if (idx >= 0) {
        gtos_voice_pool.voices[idx].active = 1;
        gtos_voice_pool.voices[idx].handle = handle;
        gtos_voice_start(idx, desc);
    }
}
