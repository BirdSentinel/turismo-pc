/* Entry point, and the routine applying the music and effects volume options. */
#if defined(VERSION_US) || defined(VERSION_EU)
#include <stdio.h>

#include "callback.h"
#include "gtos_state.h"

extern unsigned char g_gtos_bgm_volume_level;
extern unsigned char g_gtos_sfx_volume_level;
extern int sample_volume;
extern short cd_audio_volume;
extern unsigned int g_crt_heap_cur;
extern void *g_crt_heap_end;
extern CbNode sound_node;
extern GtosSpuState gtos_state;
extern char g_gtos_exec_launch_kind;
extern signed char g_gtos_exec_arcade_mode;
extern char g_gtos_sysdat_buf[];

void seq_set_master_volume(unsigned short vol);
void spu_set_cd_volume(int shift);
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
int ResetCallback(void);
int CdInit();
int ResetGraph();
void DecDCTReset();
void InitGeom();

static const char s_system_dat[] = "system.dat";

void apply_volume(void)
{
    int effects = (g_gtos_sfx_volume_level * 16384) / 255;
    int sequence = (g_gtos_bgm_volume_level * 16384) / 255;
    int cd = (g_gtos_bgm_volume_level * 32767) / 255;

    sample_volume = effects;
    seq_set_master_volume(sequence);
    cd_audio_volume = cd;
    spu_set_cd_volume(0);
}

int main(void)
{
    char *stateBase;
    unsigned int area = (unsigned int)g_crt_heap_end;
    unsigned int size = g_crt_heap_cur;
    unsigned int end = area + size;

    printf("Heap: area = %08X, size = %08X, end = %08X\n", area, size, end);
    printf("Menu: other = %08X\n", 0x28730);
    if (end > 0x801eff00U) {
        printf("Warning: not enough memory.\n");
    }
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
#ifdef VERSION_EU
    gtos_sound_set_rate(50);
    seq_set_rate(50);
#else
    gtos_sound_set_rate(60);
    seq_set_rate(60);
#endif
    spu_set_reverb_mode(4);
    spu_set_reverb_enable(1);
    apply_volume();
    stateBase = &g_gtos_exec_launch_kind;
    g_gtos_exec_arcade_mode = 0;
    pad_config_init_default(stateBase - 114);
    pad_config_init_default(stateBase - 73);
    system_data_load(s_system_dat, g_gtos_sysdat_buf, 16384);
    stream_file_locate();
    load_sfx_bank(0);
    music_file_init();
    spu_set_cd_enable_us(1);
    if (((unsigned char *)stateBase)[-27576] == 0) {
        ((unsigned char *)stateBase)[-27576] = 1;
        fade_to_black();
        play_opening_movie();
    }
    spu_set_reverb_depth(10922, 10922);
    for (;;) {
        gtos_main_loop();
    }
}
#endif
