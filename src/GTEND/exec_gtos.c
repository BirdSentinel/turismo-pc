/* Leaves the ending: loads gtos.exe, hands the game state over in SPU RAM, stops
   the pads, sound and callbacks, and jumps to the loaded program. */
extern char g_gtend_gtos_state[];
int cd_file_load_retry();
void gtos_state_save();
int psx_exe_launch();
void pad_shutdown();
int vsync_list_shutdown();
void sound_driver_quit();
void heap_init();
void StopCallback();

void exec_gtos(void)
{
    int image;

    heap_init();
    image = cd_file_load_retry((int)"gtos.exe", 0, 0, 0);
    gtos_state_save((int)g_gtend_gtos_state);
    pad_shutdown();
    sound_driver_quit();
    vsync_list_shutdown();
    StopCallback();
    psx_exe_launch(image);
}
