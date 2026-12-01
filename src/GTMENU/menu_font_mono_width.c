int strlen(const char *);

static int menu_font_mono_width(int mode, const char *str)
{
    int scale;

    switch (mode) {
    case 0:
        scale = 16;
        break;
    case 1:
        scale = 24;
        break;
    case 2:
    case 3:
        scale = 18;
        break;
    default:
        return 0;
    }

    return strlen(str) * scale;
}
