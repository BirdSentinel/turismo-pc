extern int g_gtmain_iso_cached_dir_lba;
extern char *g_gtmain_iso_path_cursor;
extern int g_gtmain_iso_root_dir_buf;
extern char g_gtmain_iso_path_buf[];
int strcmp();
void crt_strcpy();

int iso_dir_cache_lookup(char *path)
{
    if (strcmp(g_gtmain_iso_path_buf, path) == 0 || (*path == 0 && g_gtmain_iso_root_dir_buf != 0)) {
        return g_gtmain_iso_cached_dir_lba;
    }
    g_gtmain_iso_path_cursor = g_gtmain_iso_path_buf + 1;
    crt_strcpy(g_gtmain_iso_path_buf, path);
    return -1;
}
