/* Plays a sound-effect bank sample at full volume, panned to the centre. */
#include "inst_bank.h"

extern struct InstBank g_gtos_sfx_inst_bank;
void sound_play_stereo(int, int);

void play_sfx_centred(int index)
{
    sound_play_stereo(index * sizeof(struct Sample) + (int)g_gtos_sfx_inst_bank.samples, 0);
}
