void *course_fixup_models(unsigned int *a0)
{
    unsigned int n = a0[0];
    unsigned int i;
    char *p = (char *)a0 + ((n << 2) + 4);
    for (i = 0; i < n; i++) {
        *(char **)((char *)a0 + 4 + i * 4) = p;
        p += (*(unsigned short *)p << 3) + 4;
    }
    return p;
}
