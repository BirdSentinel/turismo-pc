int font_string_width(int, char *);
void font_print_string(void *, int, int, char *);

void draw_fixed_number_text(void *a0, int a1, int a2, unsigned char *a3, int a4)
{
    char buf[2];
    int dw, cw, mw;
    unsigned char c;

    buf[1] = 0;
    switch (a4) {
    case 1:
        dw = 7;
        cw = 3;
        mw = 7;
        break;
    case 2:
        dw = 8;
        cw = 4;
        mw = 8;
        break;
    case 3:
    default:
        dw = 13;
        cw = 5;
        mw = 9;
        break;
    }
    while ((c = *a3++) != 0) {
        int w;
        int x;
        buf[0] = c;
        w = font_string_width(a4, buf);
        if ((unsigned int)(c - '0') < 10) {
            a1 += dw;
            x = a1 - ((dw + w) >> 1);
        } else if ((signed char)c == '-') {
            a1 += mw;
            x = a1 - ((dw + w) >> 1);
        } else {
            x = a1;
            a1 += cw;
        }
        font_print_string(a0, x, a2, buf);
    }
}
