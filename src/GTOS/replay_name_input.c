extern char g_gtos_mc_osk_edit_state[];
extern signed char g_gtos_replay_list_dirty;
int keyboard_input_update(char *, int);

int replay_name_input(int a0)
{
    int r = -1;
    switch (keyboard_input_update(g_gtos_mc_osk_edit_state, a0)) {
    case -2:
        r = -2;
        break;
    case 0:
        g_gtos_replay_list_dirty = 1;
        r = 0;
        break;
    }
    return r;
}
