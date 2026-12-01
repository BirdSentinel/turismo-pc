/* Loads the sound archive's instrument bank 2, its samples at SPU address 0x2c800. */
#include "inst_bank.h"

void gtmain_load_inst_bank();

static void load_extra_inst_bank(struct InstBank *bank, int buf, int unused)
{
    gtmain_load_inst_bank(bank, 0x2c800, buf, unused, 2);
}
