/* Reuse the cached directory sector or remember a new path. */
#include <string.h>
#include "cd_directory.h"

void crt_strcpy();

int cd_dir_cache_lookup(char *path)
{
    if (strcmp(g_gtmenu_cd_dir_cached_path, path) == 0 || (*path == 0 && cd_dir_root_buf != 0)) {
        return cd_dir_lba;
    }
    cd_dir_path_next = g_gtmenu_cd_dir_cached_path + 1;
    crt_strcpy(g_gtmenu_cd_dir_cached_path, path);
    return -1;
}
