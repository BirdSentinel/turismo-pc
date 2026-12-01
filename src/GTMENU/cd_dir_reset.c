#include "cd_directory.h"

void cd_dir_reset(void)
{
    cd_dir_lookup_state = CD_DIR_IDLE;
    cd_dir_lba = -1;
    g_gtmenu_cd_dir_cached_path[0] = 0;
}
