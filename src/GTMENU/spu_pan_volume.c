/* Set stereo voice gains from volume and pan. */
#include "spu_voice.h"

extern unsigned short spu_pan_table[128];

void spu_pan_volume(struct VolPair *dst, int vol, int pan)
{
    dst->l = (spu_pan_table[127 - pan] * vol) >> 14;
    dst->r = (spu_pan_table[pan] * vol) >> 14;
}
