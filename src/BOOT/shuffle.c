#if defined(VERSION_US) || defined(VERSION_EU)
/* Starts a shuffled play order: position 0, then count, then a random order of 0..count-1. */
void fill_random_order();

void init_shuffle(unsigned char *shuffle, int count)
{
    shuffle[0] = 0;
    shuffle[1] = count;
    fill_random_order(shuffle + 2, count);
}
#endif
