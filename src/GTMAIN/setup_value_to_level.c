int setup_value_to_level(int a0, int a1, int a2, int a3)
{
    int max;
    a1 -= a0;
    a2 -= a0;
    if (a1 == 0) {
        return 0;
    }
    max = a3 - 1;
    a2 = (a2 * max) / a1;
    if (a2 < 0) {
        a2 = 0;
    }
    if (a2 >= a3) {
        a2 = max;
    }
    return a2;
}
