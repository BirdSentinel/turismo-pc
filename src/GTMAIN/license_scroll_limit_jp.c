int license_description_scroll_limit(int *a0)
{
    int n = 0;
    while (*a0 != 0) {
        a0++;
        n++;
    }
    n -= 7;
    if (n < 0) {
        n = 0;
    }
    return n;
}
