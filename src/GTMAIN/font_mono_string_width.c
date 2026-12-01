int crt_strlen();

static int font_mono_string_width(int mode, const char *str)
{
    int mult;

    switch (mode) {
    case 0:
        mult = 6;
        break;
    case 1:
        mult = 8;
        break;
    case 2:
        mult = 12;
        break;
    case 3:
        mult = 24;
        break;
    default:
        return 0;
    }
    return crt_strlen(str) * mult;
}
