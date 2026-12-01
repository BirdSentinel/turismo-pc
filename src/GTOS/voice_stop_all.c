#include "voice.h"

/* Invalidate every voice handle and flush pending key-offs. */

void voice_stop_all_if_initialized(void)
{
    if (gtos_sound_initialized != 0) {
        voice_stop_all();
    }
}

void voice_stop_all(void)
{
    int saved = gtos_sound_initialized;
    int i;
    struct SpuVoice *v;

    gtos_sound_initialized = 0;
    for (i = 0, v = gtos_voice_pool.voices; i < 24; i++, v++) {
        v->dirty = 2;
        v->vol.word = 0;
        v->stop = 1;
        v->trig = 0;
        v->lock = 0;
        v->active = 0;
        if (v->handle != 0) {
            *v->handle = -1;
            v->handle = 0;
        }
    }
    gtos_voice_update();
    gtos_sound_initialized = saved;
}
