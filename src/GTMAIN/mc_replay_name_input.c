#include "keyboard_input.h"
extern char g_gtmain_replay_title_kb_state[];
extern signed char g_gtmain_replay_title_edited_flag;

static int mc_replay_name_input(int a0)
{
    int r = -1;
    switch (keyboard_input((KbState *)g_gtmain_replay_title_kb_state, (unsigned short *)a0)) {
    case -2:
        r = -2;
        break;
    case 0:
        g_gtmain_replay_title_edited_flag = 1;
        r = 0;
        break;
    }
    return r;
}
asm("\t.globl\treplay_name_input\nreplay_name_input = mc_replay_name_input\n");
