extern signed char g_gtmain_replay_folder_blocks;
extern signed char g_gtmain_replay_folder_max_blocks;
extern char *g_gtmain_mc_replay_header_ptr;
int menu_step_cursor(unsigned short, int, int, int, int, int, int);

static int mc_replay_blocks_input(unsigned short *pad)
{
    int result;
    signed char *blocks;
    unsigned short pressed;
    unsigned short repeat;
    int max_blocks;
    int buttons;
    int prev_blocks;
    int next_blocks;

    result = -1;
    blocks = &g_gtmain_replay_folder_blocks;
    pressed = pad[2];
    repeat = pad[4];
    max_blocks = g_gtmain_replay_folder_max_blocks;
    buttons = pressed | repeat;
    prev_blocks = *blocks;
    next_blocks = menu_step_cursor(buttons, prev_blocks - 0x2, max_blocks - 0x1, 0x80, 0x20, 0, 0) + 2;
    *blocks = next_blocks;
    if ((buttons & 0x6000) != 0) {
        char **header = &g_gtmain_mc_replay_header_ptr;

        (*header)[1] = next_blocks;
        *(short *)(*header + 4) = (((unsigned char *)*header)[1] << 6) - 47;
        result = *blocks;
    }
    if ((buttons & 0x9000) != 0) {
        result = -2;
    }
    return result;
}
asm("\t.globl\tmc_select_replay_blocks\nmc_select_replay_blocks = mc_replay_blocks_input\n");
