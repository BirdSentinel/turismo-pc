/* Waits for the next vblank; nothing calls it. */
int VSync();
static int ending_wait_vblank(int vblank_mode, int pass_first, int pass_second, int pass_third)
{
    return VSync(0, pass_first, pass_second, pass_third);
}
