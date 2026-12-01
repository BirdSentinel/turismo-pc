#include "voice.h"

/* Notes and base notes use 8 fractional bits per semitone. */

extern unsigned short gtos_pitch_table[384];

unsigned short note_to_spu_pitch(int note, int base)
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
    p = gtos_pitch_table[(unsigned int)diff >> 3];
    return (oct > 0) ? (p << oct) : (p >> -oct);
}
