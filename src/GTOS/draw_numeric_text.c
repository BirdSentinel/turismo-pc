int font_string_width_gtos(int, char *);
void bmp_font_draw_string(int, int, int, char *);

void draw_numeric_text(int a0, int a1, int a2, unsigned char *a3, int a4)
{
    int step, sp, dash;
    char buf[2];
    unsigned char c;

    buf[1] = 0;
    switch (a4) {
    case 1:
        step = 7;
        sp = 3;
        dash = 7;
        break;
    case 2:
        step = 8;
        sp = 4;
        dash = 8;
        break;
    case 3:
    default:
        step = 13;
        sp = 5;
        dash = 9;
        break;
    }
    while ((c = *a3++) != 0) {
        int w, x;
        buf[0] = c;
        w = font_string_width_gtos(a4, buf);
        if (c >= '0' && c <= '9') {
            a1 += step;
            x = a1 - ((step + w) >> 1);
        } else if ((signed char)c == '-') {
            a1 += dash;
            x = a1 - ((step + w) >> 1);
        } else {
            x = a1;
            a1 += sp;
        }
        bmp_font_draw_string(a0, x, a2, buf);
    }
}
