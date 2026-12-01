#include "keyboard_input.h"
extern char g_gtmain_replay_title_kb_state[];
extern char g_gtmain_kb_text_buffer[];
extern short g_gtmain_replay_list_selected_idx;
extern char *g_gtmain_mc_replay_header_ptr;

void mc_replay_name_init(void)
{
    int idx;
    gtmain_keyboard_state_init((KbState *)g_gtmain_replay_title_kb_state, 31, 256, g_gtmain_kb_text_buffer);
    idx = g_gtmain_replay_list_selected_idx;
    if (idx >= 0) {
        keyboard_set_text((KbState *)g_gtmain_replay_title_kb_state, g_gtmain_mc_replay_header_ptr + (idx * 52 + 8));
    }
}
