/* The CD driver's state, and the routine that returns the drive to its idle callbacks. */
#include "cd_read_async.h"

struct CdDriverState g_gtmenu_cd_driver_state = {
    cd_read_default_sector_cb, 0x7fff, 0, 0, 0, 4, 0, 1, 0, 0, 0x801fff00,
};
asm("\t.globl\tg_gtmenu_cd_last_intr_status\ng_gtmenu_cd_last_intr_status = g_gtmenu_cd_driver_state + 6\n");
asm("\t.globl\tg_gtmenu_cd_pending_cmd\ng_gtmenu_cd_pending_cmd = g_gtmenu_cd_driver_state + 7\n");
asm("\t.globl\tg_gtmenu_cd_read_abort_flag\ng_gtmenu_cd_read_abort_flag = g_gtmenu_cd_driver_state + 8\n");
asm("\t.globl\tg_gtmenu_cd_error_state\ng_gtmenu_cd_error_state = g_gtmenu_cd_driver_state + 9\n");
#if defined(VERSION_US) || defined(VERSION_EU)
asm("\t.globl\tg_gtmenu_cd_status_code_west\ng_gtmenu_cd_status_code_west = g_gtmenu_cd_driver_state + 9\n");
#endif
asm("\t.globl\tg_gtmenu_cd_active_op\ng_gtmenu_cd_active_op = g_gtmenu_cd_driver_state + 10\n");
asm("\t.globl\tg_gtmenu_cd_probe_fsm_state\ng_gtmenu_cd_probe_fsm_state = g_gtmenu_cd_driver_state + 11\n");
asm("\t.globl\tg_gtmenu_cd_disc_ready_state\ng_gtmenu_cd_disc_ready_state = g_gtmenu_cd_driver_state + 12\n");
asm("\t.globl\tg_gtmenu_cd_mode_param\ng_gtmenu_cd_mode_param = g_gtmenu_cd_driver_state + 16\n");
asm("\t.globl\tg_gtmenu_exec_stack_top\ng_gtmenu_exec_stack_top = g_gtmenu_cd_driver_state + 20\n");
void cd_idle_sync_cb(unsigned char intr, int *result);
int CdSyncCallback();
int CdReadyCallback();
int cd_set_idle_callbacks(void)
{
    CdSyncCallback((int)cd_idle_sync_cb);
    CdReadyCallback(0);
    g_gtmenu_cd_driver_state.active_op = 0;
    return 0;
}
