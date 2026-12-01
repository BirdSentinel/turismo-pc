#ifdef VERSION_US
char *crt_strcpy(char *, const char *);
void crt_sprintf_gtos_alias(char *, const char *, ...);

char *format_lap_time_us(char *text, unsigned int time)
{
    int ms, sec, min, hr;

    if (time == 0 || time == 0xffffffffU) {
        return crt_strcpy(text, "--:--:---");
    }
    if (time > 35999999) {
        time = 35999999;
    }
    ms = time;
    sec = ms / 1000;
    min = sec / 60;
    ms -= sec * 1000;
    sec -= min * 60;
    hr = min / 60;
    min -= hr * 60;
    if (hr == 0) {
        crt_sprintf_gtos_alias(text, "%2d:%02d:%03d", min, sec, ms);
    } else {
        crt_sprintf_gtos_alias(text, "%d-%02d'%02d\"%d", hr, min, sec, ms / 100);
    }
    return text;
}
#endif
