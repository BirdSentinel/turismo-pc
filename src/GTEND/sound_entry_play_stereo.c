/* Plays a sound effect centred, or a stereo pair of entries hard left and
   hard right. */

#include "sound_entry.h"

void sound_entry_play_stereo(SoundEntry *entry, int stereo)
{
    if (stereo == 0) {
        sound_entry_play(entry, 0x4000, 0x40, 0);
    } else {
        sound_entry_play(entry, 0x4000, 0, 0);
        sound_entry_play(entry + 1, 0x4000, 0x7f, 0);
    }
}
