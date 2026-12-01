void *course_fixup_header_lists(char *a0)
{
    char *p = a0 + 404;
    int i;
    for (i = 0; i < 33; i++) {
        *(char **)(a0 + 0x110 + i * 4) = p;
        p += (*(int *)p * 28 + 4);
    }
    return p;
}
