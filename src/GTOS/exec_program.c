/* Launch: saves the state block to SPU RAM, shuts the system down and enters the next exe. */
#include "gtos_state.h"

const char *exe_names[] = {
    "gtmain.exe",
    "gtmenu.exe",
    "gtmain.exe",
    "gtend.exe",
#if defined(VERSION_US) || defined(VERSION_EU)
    "gtos.exe",
#endif
};
extern int g_gtos_session_vsync_ticks;
extern GtosSpuState gtos_state;
#if defined(VERSION_US)
extern char g_gtos_us_shared_scratch_buf[];
#elif defined(VERSION_EU)
extern char g_gtos_eu_shared_scratch_buf[];
#else
extern char g_gtos_jp_shared_scratch_buf[];
#endif
int cd_load_file_retry();
void spu_state_save();
int exec_boot_image();
void mc_events_close();
void pad_sys_stop_jp();
int vsync_list_stop();
void gtos_sound_quit();
long StopCARD();
void heap_init();
int StopCallback();

#if defined(VERSION_US) || defined(VERSION_EU)
void stop_system();
#endif

int exec_program(int program)
{
    int image;

    heap_init();
#if defined(VERSION_US)
    image = cd_load_file_retry((int)exe_names[program], (int)g_gtos_us_shared_scratch_buf, 0, 0);
#elif defined(VERSION_EU)
    image = cd_load_file_retry((int)exe_names[program], (int)g_gtos_eu_shared_scratch_buf, 0, 0);
#else
    image = cd_load_file_retry((int)exe_names[program], (int)g_gtos_jp_shared_scratch_buf, 0, 0);
#endif
    g_gtos_session_vsync_ticks = 0;
    spu_state_save(&gtos_state);
#if defined(VERSION_US) || defined(VERSION_EU)
    stop_system();
#else
    mc_events_close();
    StopCARD();
    pad_sys_stop_jp();
    gtos_sound_quit();
    vsync_list_stop();
    StopCallback();
#endif
    return exec_boot_image(image);
}
