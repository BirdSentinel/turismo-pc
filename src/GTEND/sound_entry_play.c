/* Play a sound-effect entry on a free voice at the given volume and pan. */

#include "sound_entry.h"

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
void sound_calc_pan_vol();
int sound_calc_pitch();
void voice_play();
#if defined(VERSION_US) || defined(VERSION_EU)
extern int g_sfx_master_volume;
#endif

/* A negative prio takes the entry's own priority. */
void sound_entry_play(SoundEntry *entry, int vol, int pan, int prio)
{
    struct VoiceParam param;

#if defined(VERSION_US) || defined(VERSION_EU)
    if (g_sfx_master_volume == 0) {
        return;
    }
    vol *= g_sfx_master_volume;
    vol /= 0x4000;
#endif
    sound_calc_pan_vol(&param.vol, (vol * entry->volume) / 0x4000, pan);
    param.pitch = (short)sound_calc_pitch(entry->note << 8, entry->base_note);
    param.adsr1 = entry->adsr1;
    param.adsr = entry->adsr;
    param.ssa = entry->ssa;
    if (prio < 0) {
        param.prio = entry->prio;
    } else {
        param.prio = prio;
    }
    param.rev = entry->rev;
    voice_play(0, &param);
}
