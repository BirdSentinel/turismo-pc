char *crt_getenv(const char *name);
char *str_skip_token(char *s, char sep);
char *str_copy_token(char *s, char *out, char sep);

char *crt_getenv_csv_field(const char *name, int idx, char *out)
{
    char *p;
    int i;

    p = crt_getenv(name);
    for (i = 0; i < idx; i++) {
        if (*p == 0) {
            return 0;
        }
        p = str_skip_token(p, ',');
    }
    if (*p == 0) {
        return 0;
    }
    str_copy_token(p, out, ',');
    return out;
}
