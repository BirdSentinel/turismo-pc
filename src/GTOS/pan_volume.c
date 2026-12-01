#include "voice.h"

/* Convert volume and pan to left and right voice volumes. */

extern unsigned short gtos_pan_table[128];

void pan_volume(short *dst, int vol, int pan)
{
    dst[0] = (gtos_pan_table[127 - pan] * vol) >> 14;
    dst[1] = (gtos_pan_table[pan] * vol) >> 14;
}
