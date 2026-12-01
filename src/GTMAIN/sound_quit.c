#include "sound_driver.h"

extern int sound_initialized;
extern unsigned char g_gtmain_spu_reverb_active;
extern void SpuQuit();
int spu_set_reverb_mode(int mode, ...);
int sound_stop_all();

void sound_quit(void)
{
    if (sound_initialized != 0) {
        sound_initialized = 0;
        sound_stop_all();
        if (g_gtmain_spu_reverb_active != 0) {
            spu_set_reverb_mode(0);
            spu_set_reverb_enabled(0);
        }
        SpuQuit();
    }
}
