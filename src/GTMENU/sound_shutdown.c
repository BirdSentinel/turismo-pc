/* Shut the sound driver down. */
void spu_driver_quit();
void gtmenu_sound_quit(void)
{
    spu_driver_quit();
}
