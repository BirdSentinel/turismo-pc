int random_next(int *seed)
{
    int prev;
    int next;

    prev = *seed;
    next = prev + (prev << 4) + 0x11;
    *seed = next;
    return next;
}
#if defined(VERSION_US) || defined(VERSION_EU)
asm("\t.globl\tlcg_next\nlcg_next = random_next\n");
#endif
