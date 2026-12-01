/* Fills order[] with 0..count-1 in random order. */
#if defined(VERSION_US) || defined(VERSION_EU)
unsigned int timer_seed_west(void);
unsigned int lcg_next(unsigned int *);

void fill_random_order(unsigned char *order, int count)
{
    unsigned int seed[1];
    int i;

    seed[0] = timer_seed_west();
    for (i = 0; i < count; i++) {
        unsigned int v;
        int j;
        do {
            v = lcg_next(seed) % (unsigned int)count;
            for (j = 0; j < i; j++) {
                if (order[j] == v) {
                    break;
                }
            }
        } while (i != j);
        order[i] = v;
    }
}
#endif
