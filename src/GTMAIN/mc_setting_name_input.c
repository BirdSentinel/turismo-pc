#include "keyboard_input.h"
extern char g_gtmain_setting_name_kb_state[16];

int mc_setting_name_input(int input_buttons)
{
    int status = -1;

    switch (keyboard_input((KbState *)g_gtmain_setting_name_kb_state, (unsigned short *)input_buttons)) {
    case -2:
        status = -2;
        break;
    case 0:
        status = 0;
        break;
    }
    return status;
}
asm("\t.globl\tsetting_name_input\nsetting_name_input = mc_setting_name_input\n");
