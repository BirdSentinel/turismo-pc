#include "sound_driver.h"

typedef struct {
    unsigned short f0;
    short f2;
    unsigned short f4;
    unsigned short f6;
    unsigned char f8;
    unsigned char after_prio_padding;
    unsigned char fa;
    unsigned char padb;
    unsigned char fc;
    unsigned char padd[3];
    int f10;
} SoundEntry;

extern unsigned char g_gtmain_sfx_volume_setting;
extern int g_gtmain_sfx_entry_table;
void voice_set_pitch();
void voice_key_off();
void voice_release();
void car_voice_update(signed char *handle, int id, int vol, int pan, int priority, int pitch)
{
    SoundEntry *entry;
    int p;
    struct VoiceDesc param;

#if defined(VERSION_US) || defined(VERSION_EU)
    if (g_gtmain_sfx_volume_setting != 0)
#else
    if (g_gtmain_sfx_volume_setting == 0)
#endif
    {
        if (vol != 0) {
            entry = (SoundEntry *)(id * 20 + g_gtmain_sfx_entry_table);
#if defined(VERSION_US) || defined(VERSION_EU)
            vol *= g_gtmain_sfx_volume_setting + 1;
            vol /= 256;
#endif
            if (vol >= 0x4000) {
                vol = 0x3fff;
            }
            voice_pan_volume(&param.vol, (vol * entry->f2) / 0x4000, pan);
            p = voice_note_to_pitch(entry->fc << 8, entry->f4);
            p *= pitch;
            p /= 0x1000;
            if (*handle >= 0) {
                voice_set_pitch(handle, p & 0xffff);
                voice_set_volume(handle, &param.vol);
            } else {
                param.pitch = p;
                param.length = entry->f6;
                param.adsr = entry->f10;
                param.ssa = entry->f0;
                if (priority < 0) {
                    param.prio = entry->f8;
                } else {
                    param.prio = priority;
                }
                param.rev = entry->fa;
                voice_play(handle, &param);
            }
        } else if (*handle >= 0) {
            voice_key_off(handle);
            voice_release(handle);
        }
    }
}
