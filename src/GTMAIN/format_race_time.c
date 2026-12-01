char *crt_strcpy(char *, char *);
void crt_sprintf_gtos_alias(char *, char *, ...);

char *format_race_time(char *a0, unsigned int a1)
{
    int ms, sec, min, hr;

    if (a1 == 0 || a1 == 0xffffffff) {
        return crt_strcpy(a0, "--:--:---");
    }
    if (a1 > 35999999) {
        a1 = 35999999;
    }
    ms = a1;
    sec = ms / 1000;
    min = sec / 60;
    ms -= sec * 1000;
    sec -= min * 60;
    hr = min / 60;
    min -= hr * 60;
    if (hr == 0) {
        crt_sprintf_gtos_alias(a0, "%2d:%02d:%03d", min, sec, ms);
    } else {
        crt_sprintf_gtos_alias(a0, "%d-%02d'%02d\"%d", hr, min, sec, ms / 100);
    }
    return a0;
}
