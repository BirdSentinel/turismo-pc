/* Start-up: CD, sound, memory card, pad, graphics and the VSync callback list. */
#include "sound_driver.h"
#include <sys/types.h>
#include <libgte.h>
#include <libapi.h>
#include <libetc.h>
#include <libgpu.h>
#include <libcd.h>
#include "mc_events.h"
#include "psx_hw.h"

extern char g_gtmain_main_vsync_node[];
extern char g_system_dat_buf[];
extern char g_gtmain_runtime_lang_cfg[];
void gtmain_audio_tick(void);
void spu_read_gtos_state();
int load_system_dat();
void pad_init_direct();
int vsync_system_init();
void vsync_list_add();
void sound_init();
void sound_set_rate(int);
void seq_driver_init();
void seq_set_rate();
int spu_set_reverb_mode();

/* The fn and prio words of a VSync list node (struct VSyncNode in vsync_list_add's unit). */
struct VSyncHandler {
    void (*fn)(void);
    unsigned int prio;
};

#if defined(VERSION_US) || defined(VERSION_EU)
void load_msg_dat(void);
#endif

void gtmain_init(void)
{
    struct VSyncHandler *node;

    ResetCallback();
    CdInit();
    sound_init();
    InitCARD(0);
    StartCARD();
    _bu_init();
    pad_init_direct();
    ResetGraph(3);
#ifdef VERSION_EU
    SetVideoMode(1);
#endif
    InitGeom();
    vsync_system_init(1);
    mc_open_events();
    *(volatile unsigned short *)RCNT2_TARGET_ADDR = 0xffff;
    spu_read_gtos_state(g_gtmain_runtime_lang_cfg);
    node = (struct VSyncHandler *)g_gtmain_main_vsync_node;
    node->fn = gtmain_audio_tick;
    node->prio = -1;
    vsync_list_add((char *)node - 8);
    seq_driver_init();
#ifdef VERSION_EU
    sound_set_rate(50);
    seq_set_rate(50);
#else
    sound_set_rate(60);
    seq_set_rate(60);
#endif
    spu_set_reverb_mode(4);
    spu_set_reverb_enabled(1);
    load_system_dat("system.dat", g_system_dat_buf, 0x4000);
#if defined(VERSION_US) || defined(VERSION_EU)
    load_msg_dat();
#endif
}
