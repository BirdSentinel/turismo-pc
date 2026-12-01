/* Fade the BGM sequence out and stop it. */
#include "sequence.h"

extern char bgm_seq[];
void gtmenu_seq_fade_volume_gtmenu();

void bgm_stop(void)
{
    int seq;

    seq = (int)bgm_seq;
    gtmenu_seq_fade_volume_gtmenu(seq, 0, 0x3e8);
    seq_stop((struct Seq *)seq);
}
