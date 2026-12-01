#include "keyboard_input.h"
extern char g_gtmain_license_name_kbd_state[];
extern char g_gtmain_player_name_entry_buf[];
extern int g_gtmain_quick_menu_next_session_flag;

int license_name_entry_init(void)
{
    KbState *kb;

    kb = (KbState *)g_gtmain_license_name_kbd_state;
    gtmain_keyboard_state_init(kb, 0xb, 0x80, (char *)&g_gtmain_quick_menu_next_session_flag);
    keyboard_set_text(kb, g_gtmain_player_name_entry_buf);
    return 0;
}
