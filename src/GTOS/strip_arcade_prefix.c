int strncmp();

char *strip_arcade_prefix(char *a0)
{
    if (strncmp(a0, "ARCADE ", 7) == 0) {
        a0 += 7;
    }
    return a0;
}
