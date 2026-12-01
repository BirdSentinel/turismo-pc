/* Convert a note and a sample base note to SPU pitch. */
#include "spu_voice.h"

extern unsigned short spu_pitch_table[384];

unsigned short spu_note_to_pitch(int note, int base)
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
    p = spu_pitch_table[(unsigned int)diff >> 3];
    return (oct > 0) ? (p << oct) : (p >> -oct);
}
