void menu_play_sfx(int);

int step_clamped_value(int n, int lo, int hi, int left, int right)
{
    if (left) {
        menu_play_sfx(0);
        --n;
        if (n < lo)
            n = lo;
    }
    if (right) {
        menu_play_sfx(0);
        ++n;
        if (hi < n)
            n = hi;
    }
    return n;
}
