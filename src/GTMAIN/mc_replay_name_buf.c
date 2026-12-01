extern char g_gtmain_kb_text_buffer[];

static int mc_replay_name_buf(void)
{
    return (int)g_gtmain_kb_text_buffer;
}
asm("\t.globl\tname_input_buffer\nname_input_buffer = mc_replay_name_buf\n");
