/* C runtime environment lookup: the "NAME=value" string whose name is the first len bytes of name. */
extern char g_system_dat_buf[];
int crt_memcmp(const void *a, const void *b, int n);
int crt_strlen(const char *s);

char *crt_env_find(const char *name, int len)
{
    char *entry = *(char **)(g_system_dat_buf + 0x44);

    while (*entry != 0) {
        if (entry[len] == '=' && crt_memcmp(entry, name, len) == 0) {
            return entry;
        }
        entry += crt_strlen(entry) + 1;
    }
    return 0;
}
