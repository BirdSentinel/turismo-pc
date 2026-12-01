/* Entry point: starts the libraries, restores the state block from SPU RAM, loads system.dat and enters the main loop. */
#if !defined(VERSION_US) && !defined(VERSION_EU)

#include "callback.h"
#include "gtos_state.h"

const char s_system_dat[] = "system.dat";
extern short cd_audio_volume;
extern CbNode sound_node;
extern GtosSpuState gtos_state;
extern char g_gtos_exec_launch_kind;
extern signed char g_gtos_exec_arcade_mode;
extern char g_gtos_sysdat_buf[];

void sound_vsync();
void fade_to_black();
void play_opening_movie();
void load_sfx_bank();
void gtos_main_loop();
void spu_state_load();
void pad_config_init_default();
int system_data_load();
void stream_file_locate();
void music_file_init();
void pad_sys_init();
int vsync_list_init();
void mc_events_open();
void vsync_cb_register();
void spu_set_cd_enable_us();
void gtos_sound_init();
void gtos_sound_set_rate();
void seq_sys_init();
void seq_set_rate();
int spu_set_reverb_mode();
void spu_set_reverb_enable();
void spu_set_reverb_depth();
void InitCARD();
long StartCARD(void);
void _bu_init();
void DecDCTReset();
int CdInit();
int ResetGraph();
void InitGeom();
int ResetCallback(void);

int main(void)
{
    char *stateBase;

    ResetCallback();
    CdInit();
    gtos_sound_init();
    InitCARD(0);
    StartCARD();
    pad_sys_init();
    _bu_init();
    ResetGraph(3);
    DecDCTReset(0);
    InitGeom();
    vsync_list_init(1);
    mc_events_open();
    spu_state_load(&gtos_state);
    {
        void (**cb)(void) = &sound_node.fn;
        cb[0] = sound_vsync;
        ((int *)cb)[1] = -1;
        vsync_cb_register(&sound_node);
    }
    seq_sys_init();
    gtos_sound_set_rate(60);
    seq_set_rate(60);
    spu_set_reverb_mode(4);
    spu_set_reverb_enable(1);
    stateBase = &g_gtos_exec_launch_kind;
    g_gtos_exec_arcade_mode = 0;
    pad_config_init_default(stateBase - 116);
    pad_config_init_default(stateBase - 75);
    system_data_load(s_system_dat, g_gtos_sysdat_buf, 16384);
    stream_file_locate();
    load_sfx_bank(0);
    music_file_init();
    spu_set_cd_enable_us(1);
    cd_audio_volume = 32767;
    if (((unsigned char *)stateBase)[-27576] == 0) {
        ((unsigned char *)stateBase)[-27576] = 1;
        fade_to_black();
        play_opening_movie();
    }
    spu_set_reverb_depth(10922, 10922);
    gtos_main_loop();
}

#endif
