int setup_level_to_value(int a0, int a1, int a2, int a3)
{
    int v = a0 + (a2 * (a1 - a0)) / (a3 - 1);
    if (v < a0) {
        v = a0;
    }
    if (v > a1) {
        v = a1;
    }
    return v;
}
