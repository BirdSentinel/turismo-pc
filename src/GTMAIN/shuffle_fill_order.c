int random_next(int *);

void shuffle_fill_order(unsigned char *order, int count)
{
    int state;
    int n = 0;
    unsigned int pick;
    int i;

    state = *(volatile unsigned short *)0x1f801120;
    while (n < count) {
        do {
            pick = (unsigned int)random_next(&state) % count;
            for (i = 0; i < n; i++) {
                if (order[i] == pick) {
                    break;
                }
            }
        } while (n != i);
        order[n++] = pick;
    }
}
#if !defined(VERSION_US) && !defined(VERSION_EU)
asm("\t.globl\tfill_random_order\nfill_random_order = shuffle_fill_order\n");
#endif
