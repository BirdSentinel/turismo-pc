/* Lid opened: report the error, clear the drive mode, restart the disc probe and drop the
 * cached directory. */
#include "cd_directory.h"

extern unsigned char g_gtmenu_cd_error_state;
extern unsigned char g_gtmenu_cd_probe_fsm_state;
extern unsigned char g_gtmenu_cd_disc_ready_state;
extern unsigned char g_gtmenu_cd_mode_param;

void cd_on_lid_open(void)
{
    g_gtmenu_cd_error_state = 4;
    g_gtmenu_cd_mode_param = 0;
    g_gtmenu_cd_probe_fsm_state = 1;
    g_gtmenu_cd_disc_ready_state = 0;
    cd_dir_reset();
}
