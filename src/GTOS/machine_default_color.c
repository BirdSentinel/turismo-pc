int machine_default_color(int a0, int a1, int a2)
{
    int t = a1;
    if (a2 != 0) {
        if (a1 >= a0) {
            a1 = a0 - 1;
        }
    } else {
        t++;
        a1 = a0 - t;
        if (a1 < 0) {
            a1 = 0;
        }
    }
    return a1;
}
