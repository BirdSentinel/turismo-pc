#include "sound_driver.h"

extern char g_gtmain_runtime_lang_cfg[];
void stop_car_sounds();
void spu_write_gtos_state();
void mc_close_events();
void pad_stop_com();
int vsync_list_stop();
void StopCARD();
void StopCallback();

void gtmain_shutdown(void)
{
    stop_car_sounds();
    spu_write_gtos_state((int)g_gtmain_runtime_lang_cfg);
    mc_close_events();
    StopCARD();
    pad_stop_com();
    sound_quit();
    vsync_list_stop();
    StopCallback();
}
