/* Silence the SPU voice pool and release its handles. */
#include "spu_voice.h"

extern int g_gtmenu_spu_driver_ready;
void spu_update_voices_gtmenu(void);

void spu_silence_if_initialized(void)
{
    if (g_gtmenu_spu_driver_ready != 0) {
        spu_silence_voices();
    }
}

void spu_silence_voices(void)
{
    int saved = g_gtmenu_spu_driver_ready;
    int i;
    struct Voice *v;

    g_gtmenu_spu_driver_ready = 0;
    for (i = 0, v = g_gtmenu_spu_voices; i < 24; i++, v++) {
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
    spu_update_voices_gtmenu();
    g_gtmenu_spu_driver_ready = saved;
}
