/* C runtime getcwd: copies the current directory, "/", into buf, or into a new block of size bytes
   when buf is null; errno 22, 34 or 12 for a zero size, too small a size or no memory. */
extern int errno;
static char g_gtmain_crt_cwd_buf[128] = "/";
char *crt_strcpy();
int crt_strlen();
char *heap_alloc();

char *crt_getcwd(char *buf, int size)
{
    if (size == 0) {
        errno = 22;
        return 0;
    }
    if (crt_strlen(g_gtmain_crt_cwd_buf) >= size) {
        errno = 34;
        return 0;
    }
    errno = 0;
    if (buf != 0) {
        return crt_strcpy(buf, g_gtmain_crt_cwd_buf);
    }
    buf = heap_alloc(size);
    if (buf != 0) {
        return crt_strcpy(buf, g_gtmain_crt_cwd_buf);
    }
    errno = 12;
    return 0;
}
