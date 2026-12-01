#ifndef GTEND_INST_BANK_LOAD_H
#define GTEND_INST_BANK_LOAD_H

#include "inst_bank.h"

void gtend_load_inst_bank(struct InstBank *bank, unsigned int spu_addr, void *buf, int arg3, int index);

#endif
