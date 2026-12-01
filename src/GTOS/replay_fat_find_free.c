int replay_fat_find_free(char *a0, int a1)
{
    char *p = a0 + 512;
    for (; a1 < 1024; a1++) {
        if (*(short *)(p + a1 * 2 + 3336) == 1024) {
            return a1;
        }
    }
    return -1;
}
