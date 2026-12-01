#include "keyboard_input.h"
extern char g_gtmain_setting_name_kb_state[];
extern char g_gtmain_setting_name_input_buf[];

void mc_setting_name_init(char *a0, int a1)
{
    char *p = a0 + 512;
    gtmain_keyboard_state_init((KbState *)g_gtmain_setting_name_kb_state, 17, 256, g_gtmain_setting_name_input_buf);
    if (a1 >= 0) {
        keyboard_set_text((KbState *)g_gtmain_setting_name_kb_state, p + a1 * 116);
    }
}
