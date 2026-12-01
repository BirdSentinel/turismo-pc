#include "sound_driver.h"

extern unsigned short voice_pitch_table[384];

unsigned short voice_note_to_pitch(int note, int base)
{
    int oct = -2;
    int diff = note - base;
    int p;

    if (diff < 0) {
        do {
            diff += 3072;
            oct--;
        } while (diff < 0);
    } else {
        while (diff >= 3072) {
            diff -= 3072;
            oct++;
        }
    }
    p = voice_pitch_table[(unsigned int)diff >> 3];
    return (oct > 0) ? (p << oct) : (p >> -oct);
}
