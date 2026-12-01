#include "sound_driver.h"

extern unsigned short voice_pan_table[128];

void voice_pan_volume(struct VolPair *dst, int vol, int pan)
{
    dst->l = (voice_pan_table[127 - pan] * vol) >> 14;
    dst->r = (voice_pan_table[pan] * vol) >> 14;
}
