/* Entry point: starts the libraries, fills the state block gtos.exe starts
   from, shows the splash while gtos.exe loads, then hands it the state and runs it. */
#include "cd_load.h"
#include "gtos_state.h"
#include "pad_bindings.h"

/* The state block gtos.exe starts from; the fields set here are named by
   their offset. */
#if defined(VERSION_US)
struct GtosState {
    int magic;
    char after_magic_padding[57];
    char selected_language;
    char before_options_padding[0x6b1a];
    short view_volume;
    short view_scale;
    char after_camera_padding[1];
    char view_position;
    char mid_options_padding[5];
    char speed_unit;
    char options_gap_padding[3];
    unsigned char music_volume;
    unsigned char sfx_volume;
    char after_sfx_padding[2];
    char arcade_laps;
    char before_handicap_padding[1];
    char handicap;
    char before_sim_laps_padding[8];
    char sim_laps;
    char before_sim_handicap_padding[2];
    char sim_handicap;
    char before_bindings_padding[8];
    PadBindings bindings[2];
    char pad_tail[0x480c];
};
#elif defined(VERSION_EU)
struct GtosState {
    int magic;
    char after_magic_padding[57];
    char selected_language;
    char before_options_padding[0x6b1a];
    short view_volume;
    short view_scale;
    char after_camera_padding[1];
    char view_position;
    char mid_options_padding[9];
    unsigned char music_volume;
    unsigned char sfx_volume;
    char after_sfx_padding[2];
    char arcade_laps;
    char before_handicap_padding[1];
    char handicap;
    char before_sim_laps_padding[8];
    char sim_laps;
    char before_sim_handicap_padding[2];
    char sim_handicap;
    char before_bindings_padding[8];
    PadBindings bindings[2];
    char pad_tail[0x480c];
};
#else
struct GtosState {
    int magic;
    char pad[0x6b54];
    short view_volume;
    short view_scale;
    char after_camera_padding[13];
    char jp_arcade_laps;
    char mid_options_padding[10];
    char jp_sim_laps;
    char options_gap_padding[11];
    PadBindings bindings[2];
    char pad_tail[0x480c];
};
#endif

extern struct GtosState g_boot_gtos_state;
extern char end[];
void init_gtos_state_tables();
void show_boot_splash();
void store_gtos_state();
void start_program();
void pad_init_direct();
int vsync_init();
void pad_shutdown();
int vsync_shutdown();
void crt_memset();
int CdInit();
void SpuInit();
void SpuQuit();
int ResetGraph();
void InitGeom();
int ResetCallback();
int StopCallback();

void main(void)
{
    char *load_buf;

    ResetCallback();
    CdInit();
    pad_init_direct();
    ResetGraph(3);
    InitGeom();
    vsync_init(1);
    crt_memset(&g_boot_gtos_state, 0, sizeof(GtosSpuState));
    g_boot_gtos_state.magic = GTOS_STATE_MAGIC;
    g_boot_gtos_state.view_scale = 3809;
    g_boot_gtos_state.view_volume = 214;
#if defined(VERSION_US)
    g_boot_gtos_state.view_position = 2;
    g_boot_gtos_state.arcade_laps = 1;
    g_boot_gtos_state.sim_laps = 1;
    g_boot_gtos_state.handicap = 1;
    g_boot_gtos_state.sim_handicap = 1;
    g_boot_gtos_state.music_volume = 255;
    g_boot_gtos_state.sfx_volume = 255;
    g_boot_gtos_state.selected_language = 6;
    g_boot_gtos_state.speed_unit = 1;
#elif defined(VERSION_EU)
    g_boot_gtos_state.arcade_laps = 1;
    g_boot_gtos_state.sim_laps = 1;
    g_boot_gtos_state.handicap = 1;
    g_boot_gtos_state.sim_handicap = 1;
    g_boot_gtos_state.music_volume = 255;
    g_boot_gtos_state.sfx_volume = 255;
    g_boot_gtos_state.view_position = 0;
    g_boot_gtos_state.selected_language = 6;
#else
    g_boot_gtos_state.jp_arcade_laps = 1;
    g_boot_gtos_state.jp_sim_laps = 1;
#endif
    init_pad_bindings(&g_boot_gtos_state.bindings[0]);
    init_pad_bindings(&g_boot_gtos_state.bindings[1]);
    init_gtos_state_tables();
    load_buf = end;
    cd_load_start("gtos.exe", load_buf, 0, 0);
    show_boot_splash();
    while (cd_load_poll() != 0) {
    }
    SpuInit();
    store_gtos_state(&g_boot_gtos_state);
    SpuQuit();
    pad_shutdown();
    vsync_shutdown();
    StopCallback();
    start_program(load_buf);
}

/* BOOT common order bucket */
asm(
    "\t.comm\tg_boot_cd_load_req, 4\n"
    "\t.comm\tg_boot_cd_load_dst, 4\n"
    "\t.comm\tg_boot_cd_load_sector_off_tbl, 4\n"
    "\t.comm\tg_boot_cd_load_max_size_arr, 4\n"
);
