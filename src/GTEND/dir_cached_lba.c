extern int dir_lba;
extern char *dir_path_next;
extern void *dir_root_buf;
extern char g_gtend_iso_cached_path[];
int strcmp(char *, char *);
void crt_strcpy(char *, char *);

int dir_cached_lba(char *path)
{
    if (strcmp(g_gtend_iso_cached_path, path) == 0 || (*path == 0 && dir_root_buf != 0)) {
        return dir_lba;
    }
    dir_path_next = g_gtend_iso_cached_path + 1;
    crt_strcpy(g_gtend_iso_cached_path, path);
    return -1;
}
