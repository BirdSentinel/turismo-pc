#include "keyboard_state.h"

extern char g_gtos_mc_osk_edit_state[];
extern char g_gtos_replay_title_buf[];
extern short g_gtos_replay_edit_slot;
extern char *g_gtos_replay_header_ptr;

void replay_name_open(void)
{
    int idx;
    keyboard_state_init((KbState *)g_gtos_mc_osk_edit_state, 31, 256, g_gtos_replay_title_buf);
    idx = g_gtos_replay_edit_slot;
    if (idx >= 0) {
        kb_set_text((KbState *)g_gtos_mc_osk_edit_state, g_gtos_replay_header_ptr + (idx * 52 + 8));
    }
}
