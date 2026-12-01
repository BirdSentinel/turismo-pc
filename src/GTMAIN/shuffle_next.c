/* The next entry of a shuffled play order; at its end the order is shuffled again. */
typedef struct {
    unsigned char pos;
    unsigned char count;
    unsigned char order[1];
} Shuffle;

void fill_random_order();

unsigned char shuffle_next(Shuffle *shuffle)
{
    int pos = shuffle->pos + 1;
    if (pos == shuffle->count) {
        fill_random_order(shuffle->order, pos);
        pos = 0;
    }
    shuffle->pos = pos;
    return shuffle->order[pos];
}
