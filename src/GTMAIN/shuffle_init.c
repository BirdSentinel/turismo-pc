/* Shuffle bag: a fresh random order of count entries, drawn from the start. */
void shuffle_fill_order(unsigned char *order, int count);

void shuffle_init(char *bag, int count)
{
    bag[0] = 0;
    bag[1] = count;
    shuffle_fill_order((unsigned char *)bag + 2, count);
}
