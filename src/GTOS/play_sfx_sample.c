/* Plays a sound-effect bank sample at a volume, pan and priority. */
#include "inst_bank.h"

extern struct InstBank g_gtos_sfx_inst_bank;
void sound_play_sample(struct Sample *smpl, int vol, int pan, int prio);

void play_sfx_sample(int index, int vol, int pan, int prio)
{
    /* kept: the plain form compiles differently; cause not established */
    sound_play_sample((struct Sample *)(index * sizeof(struct Sample) + (int)g_gtos_sfx_inst_bank.samples), vol, pan, prio);
}
