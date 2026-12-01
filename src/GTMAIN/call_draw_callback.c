static void invoke_draw_callback(int draw_fn, int ot, int x, int y, int fb_y, int shade)
{
    ((int (*)())draw_fn)(ot, x, y, fb_y, shade);
}
asm("\t.globl\tcall_draw_callback\ncall_draw_callback = invoke_draw_callback\n");
