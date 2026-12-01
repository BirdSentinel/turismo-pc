#ifndef GTMENU_SEQUENCE_H
#define GTMENU_SEQUENCE_H

/* The menu program's sequencer routines that its units share. */
#include "sequence_bank.h"
#include "sequencer.h"

void seq_stop(struct Seq *seq);
void seq_unlink(struct Seq *p);

#endif
