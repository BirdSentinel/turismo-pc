#if defined(VERSION_US) || defined(VERSION_EU)
int lcg_next(int seed_ptr)
{
    int v1;
    int v2;

    v1 = *(int *)seed_ptr;
    v2 = v1 + (v1 << 4) + 0x11;
    *(int *)seed_ptr = v2;
    return v2;
}
#endif
