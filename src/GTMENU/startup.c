/* At start: reset the hardware and libraries, load system.dat, restore the saved state
 * from SPU RAM and load the notices. */

#if defined(VERSION_US) || defined(VERSION_EU)
#include <sys/types.h>
#include <libetc.h>
#include <libgte.h>
#include <libgpu.h>
#include <libcd.h>
#include <libapi.h>
#include <libpress.h>
#include "gtos_state.h"
#include "system_dat.h"

#include "cd_directory.h"
extern char g_gtmenu_west_cd_root_buf[];
extern char g_gtmenu_gtos_player_state[];
void load_notices_dat();
void gtmenu_sound_init();
void spu_driver_init();
void gtmenu_spu_state_load(GtosSpuState *state);
void model_lod_square_dists();
int load_system_dat();
void pad_hw_init();
int vsync_mgr_init();
void mc_events_open();

void gtmenu_hw_init(void)
{
    ResetCallback();
    CdInit();
    spu_driver_init();
    InitCARD(0);
    StartCARD();
    _bu_init();
    pad_hw_init();
    ResetGraph(3);
    DecDCTReset(0);
    InitGeom();
    vsync_mgr_init(1);
    mc_events_open();
    cd_dir_root_buf = g_gtmenu_west_cd_root_buf;
    model_lod_square_dists(2);
    load_system_dat("system.dat", g_system_dat_buf, 0x4000);
    gtmenu_spu_state_load((GtosSpuState *)g_gtmenu_gtos_player_state);
    load_notices_dat();
    gtmenu_sound_init();
}
#endif
