/* Plays a sound-effect entry at a volume and pan; a negative priority takes
 * the entry's own. */
#include "sound_driver.h"

/* A sound-effect table entry: its sample and how to play it. */
typedef struct {
    unsigned short ssa;
    short volume;
    unsigned short base_note;
    unsigned short length;
    unsigned char prio;
    unsigned char after_prio_padding;
    unsigned char rev;
    unsigned char padb;
    unsigned char note;
    unsigned char padd[3];
    int adsr;
} SoundEntry;

#if defined(VERSION_US) || defined(VERSION_EU)
extern int g_sfx_master_volume;
#endif

void sfx_play_entry(SoundEntry *entry, int vol, int pan, int prio)
{
    struct VoiceDesc param;

#if defined(VERSION_US) || defined(VERSION_EU)
    if (g_sfx_master_volume == 0) {
        return;
    }
    vol *= g_sfx_master_volume;
    vol /= 0x4000;
#endif
    voice_pan_volume(&param.vol, (vol * entry->volume) / 0x4000, pan);
    param.pitch = (short)voice_note_to_pitch(entry->note << 8, entry->base_note);
    param.length = entry->length;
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
