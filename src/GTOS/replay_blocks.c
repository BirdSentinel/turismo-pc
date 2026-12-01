extern signed char g_gtos_replay_alloc_blocks;
extern signed char g_gtos_replay_max_blocks;
extern char *g_gtos_replay_header_ptr;
int menu_step_value();

int mc_select_replay_blocks(unsigned short *pad)
{
    signed char *blocks = &g_gtos_replay_alloc_blocks;
    int sel;
    int buttons;
    int n;

    sel = -1;
    buttons = pad[2] | pad[4];
    n = menu_step_value(buttons, *blocks - 2, g_gtos_replay_max_blocks - 1, 0x80, 0x20, 0, 0) + 2;
    *blocks = n;
    if (buttons & 0x6000) {
        char **hp = &g_gtos_replay_header_ptr;

        (*hp)[1] = n;
        *(short *)(*hp + 4) = (((unsigned char *)*hp)[1] << 6) - 47;
        sel = *blocks;
    }
    if (buttons & 0x9000) {
        sel = -2;
    }
    return sel;
}
