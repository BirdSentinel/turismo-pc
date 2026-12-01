int clamp_int(int a0, int a1, int a2)
{
    if (a0 < a1) {
        return a1;
    }
    if (a2 < a0) {
        return a2;
    }
    return a0;
}
