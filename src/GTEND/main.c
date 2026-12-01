/* The entry: sets up the hardware and sound, plays the ending unless the state
   handed over says otherwise, then loads the front end again. */

#include "vsync_list.h"

unsigned int g_crt_heap_buf = 0x20000;

extern CbNode g_gtend_spu_vsync_cb_node;
extern unsigned char g_gtend_gtos_state[];
extern char g_system_dat_buf[];
extern short g_gtend_cd_audio_volume;

void ResetCallback(void);
void CdInit(void);
void sound_driver_init(void);
void pad_init(void);
void ResetGraph(int);
void InitGeom(void);
void vsync_list_init(int);
void sound_driver_vsync_tick_us(void);
void vsync_list_add(CbNode *);
void gtos_state_load(void *);
void exec_gtos(void);
void system_dat_load(const char *, void *, int);
void stream_dat_locate(void);
void ending_load_inst_bank(void);
void music_file_locate_us(void);
void spu_set_cd_enable_us(int);
void ending_run(void);

void main(void)
{
    ResetCallback();
    CdInit();
    sound_driver_init();
    pad_init();
    ResetGraph(3);
    InitGeom();
    vsync_list_init(1);
    g_gtend_spu_vsync_cb_node.fn = sound_driver_vsync_tick_us;
    g_gtend_spu_vsync_cb_node.prio = -1;
    vsync_list_add(&g_gtend_spu_vsync_cb_node);
    gtos_state_load(g_gtend_gtos_state);
    if (g_gtend_gtos_state[0x6bf4] == 0) {
        exec_gtos();
    }
    system_dat_load("system.dat", g_system_dat_buf, 0x4000);
    stream_dat_locate();
    ending_load_inst_bank();
    music_file_locate_us();
    spu_set_cd_enable_us(1);
    g_gtend_cd_audio_volume = 0x7fff;
    ending_run();
    exec_gtos();
}
