/* Allocate a voice and queue its playback parameters. */
#include "spu_voice.h"

int gtmenu_voice_alloc(int prio);
void xa_stream_sync_cb(int, struct VoiceDesc *);

void gtmenu_voice_play(signed char *handle, struct VoiceDesc *desc)
{
    int idx = gtmenu_voice_alloc(desc->prio);
    if (handle != 0) {
        *handle = idx;
    }
    if (idx >= 0) {
        g_gtmenu_spu_voice_state.voices[idx].active = 1;
        g_gtmenu_spu_voice_state.voices[idx].handle = handle;
        xa_stream_sync_cb(idx, desc);
    }
}
