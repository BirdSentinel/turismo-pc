/* Width of str in the fixed-pitch cell of font 0-3; 0 for any other font. */
int crt_strlen();

static int font_measure_mono(int font, char *str)
{
    int mult;

    switch (font) {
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
