#include "spu_voice.h"

/* producer: ps1-lift */
extern int g_gtmenu_spu_driver_ready;
extern void SpuQuit();
int spu_set_reverb_preset();
void spu_set_reverb_enable();

void spu_driver_quit(void)
{
    if (*(int *)(char *)&g_gtmenu_spu_driver_ready != 0) {
        *(int *)(char *)&g_gtmenu_spu_driver_ready = 0;
        spu_silence_voices();
        if (g_gtmenu_spu_voice_state.reverb_configured != 0) {
            spu_set_reverb_preset(0);
            spu_set_reverb_enable(0);
        }
        SpuQuit();
    }
}
