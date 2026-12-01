int crt_strlen(const char *);

static int font_mono_width(int font_size, const char *str)
{
    int mult;

    switch (font_size) {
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
