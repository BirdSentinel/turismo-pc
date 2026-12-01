/* Loads instrument bank 2 of an archive, the music sequences' bank, at SPU 0x2C800. */
#include "inst_bank.h"

void gtos_inst_bank_load();

void load_seq_bank(struct InstBank *bank, char *buf, int size)
{
    gtos_inst_bank_load(bank, 0x2c800, buf, size, 2);
}
