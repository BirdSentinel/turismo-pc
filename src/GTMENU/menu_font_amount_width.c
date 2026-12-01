int strlen(char *);

int menu_font_amount_width(int a0, char *a1)
{
    int w;
    int cw;
    int len;
    int i;

    if (a1 == 0) {
        return 0;
    }
    switch (a0) {
    case 0:
        cw = 14;
        break;
    case 1:
        cw = 24;
        break;
    case 2:
    case 3:
        cw = 18;
        break;
    default:
        return 0;
    }
    w = 0;
    len = strlen(a1);
    for (i = 0; i < len; i++) {
        if (a1[i] == ',') {
            w += 4;
        } else {
            w += cw;
        }
    }
    return w;
}
