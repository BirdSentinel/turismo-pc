/* Sets up the CD file load that cd_load_poll then steps. */
#include "cd_load.h"

void cd_load_start(char *filename, void *dst, unsigned int sector_off, unsigned int max_size)
{
    g_boot_cd_load_req.state = CD_LOAD_SEARCH;
    g_boot_cd_load_req.filename = filename;
    g_boot_cd_load_req.dst = dst;
    g_boot_cd_load_req.sector_off = sector_off;
    g_boot_cd_load_req.max_size = max_size;
}

asm(
    "\t.comm\tg_boot_session_vsync_ticks, 4\n"
    "\t.comm\tg_boot_global_vsync_ticks, 4\n"
);
