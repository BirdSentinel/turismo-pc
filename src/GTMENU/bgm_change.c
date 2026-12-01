#include "sequence.h"

#if defined(VERSION_US) || defined(VERSION_EU)
extern char *bgm_seq_names[14];
extern int bgm_current;
extern char bgm_seq[];
extern int inst_bank;
void bgm_start();
void bgm_stop();
int menu_seq_find();
void gtmenu_seq_init_gtmenu();

void bgm_change(int idx)
{
    int cur;
    int v2;
    int data;

    cur = bgm_current;
    v2 = inst_bank;
    if (idx != cur) {
        bgm_stop();
        data = menu_seq_find((int)bgm_seq_names[idx]);
        seq_bank_relocate((struct SeqBank *)data);
        gtmenu_seq_init_gtmenu((int)bgm_seq, data + 0xc, v2);
        bgm_current = idx;
        bgm_start();
    }
}
#endif
