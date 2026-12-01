/* Thousands separators for the menus' decimal amounts. */
int strlen(char *);
void crt_strcpy(char *, char *);

int insert_commas(char *dst, char *src)
{
    int len;
    int digits;
    int commas;
    int ret;
    int dst_i;
    int src_i;
    int i;

    if (src == 0) {
        return -1;
    }
    len = strlen(src);
    digits = len;
    if (src[0] == '-') {
        digits = len - 1;
    }
    if (digits < 4) {
        crt_strcpy(dst, src);
        return 0;
    }
    commas = digits / 3;
    if (digits % 3 == 0) {
        commas--;
    }
    ret = commas;
    dst_i = len + ret;
    src_i = len;
    dst[dst_i] = 0;
    for (i = 0; i < len + 1; i++) {
        dst[dst_i--] = src[src_i--];
        if (i != 0 && commas != 0 && (i % 3) == 0) {
            dst[dst_i--] = ',';
            commas--;
        }
    }
    return ret;
}
