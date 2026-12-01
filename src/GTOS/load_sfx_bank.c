/* Loads an archive's instrument bank as the sound-effect bank at SPU 0x1010. */
#include "inst_bank.h"

extern struct InstBank g_gtos_sfx_inst_bank;
extern char g_gtos_mdec_still_rl_buf[];
void gtos_inst_bank_load();

void load_sfx_bank(int index)
{
    gtos_inst_bank_load(&g_gtos_sfx_inst_bank, 0x1010, g_gtos_mdec_still_rl_buf, 0x800, index);
}
