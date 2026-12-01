/* Removes the vertical-blank callback. */
int VSyncCallback();

static void gtmenu_sound_stop_vsync(void)
{
    VSyncCallback(0);
}
