#include "keyboard_state.h"

extern char setting_name_keyboard[];
extern char g_gtos_setting_name_buf[];

void setting_name_open(char *buf, int slot)
{
    char *settings = buf + 512;
    keyboard_state_init((KbState *)setting_name_keyboard, 17, 256, g_gtos_setting_name_buf);
    if (slot >= 0) {
        kb_set_text((KbState *)setting_name_keyboard, settings + slot * 116);
    }
}

#ifdef VERSION_EU
char setting_name_keyboard[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 17, 0, 0, 0, 0, 0 };
void keyboard_draw_eu();
void setting_name_draw_eu(int ot, int x, int y, int state, int shade)
{
    int v1;

    v1 = x + 0x20;
    keyboard_draw_eu(ot, (int)setting_name_keyboard, v1, y + 0x30, shade);
}
#endif

#ifdef VERSION_EU
int keyboard_input_update();
int setting_name_input(int buttons)
{
    int status = -1;

    switch (keyboard_input_update(setting_name_keyboard, buttons)) {
    case -2:
        status = -2;
        break;
    case 0:
        status = 0;
        break;
    }
    return status;
}
#endif
