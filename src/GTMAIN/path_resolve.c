extern int errno;
char *crt_getcwd_default(char *buf);
int crt_strlen(const char *s);
int path_is_separator(int c);

char *path_resolve(char *dst, const char *src)
{
    int len;
    int started;
    char *p;
    int c;

    p = dst;
    if (crt_getcwd_default(p) == 0) {
        errno = 5;
        return 0;
    }
    len = crt_strlen(p);
    if (len != 1) {
        p[len++] = '/';
    }
    started = 0;
    while ((c = *src) != 0) {
        if (path_is_separator(c)) {
            if (!started) {
                p[0] = '/';
                len = 1;
            }
            src++;
        } else if (c == '.') {
            c = src[1];
            if (c == 0) {
                src++;
            } else if (path_is_separator(c)) {
                src += 2;
            } else if (c == '.') {
                if (!path_is_separator(src[2])) {
                    break;
                }
                while (len >= 2) {
                    len--;
                    if (path_is_separator(p[len - 1])) {
                        break;
                    }
                }
                src += 3;
            } else {
                goto copy;
            }
        } else {
        copy:
            while ((c = *src) != 0) {
                if (len >= 124) {
                    errno = 78;
                    return 0;
                }
                src++;
                if (c == '\\') {
                    c = '/';
                }
                p[len++] = c;
                if (c == '/') {
                    break;
                }
            }
        }
        started = 1;
    }
    p[len] = 0;
    errno = 0;
    return dst;
}
